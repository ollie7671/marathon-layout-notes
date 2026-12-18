# 10 - Ghidra import diagnostics

Date: 2026-12-18 UTC  
Scope: offline importer and analysis-environment diagnostics only.

## Findings

**The REA/Ghidra installation passes a small native-PE test. A complete semantic PE import of Marathon.exe remains unconfirmed. A documented Ghidra raw-byte import succeeds.**

The strongest explanation supported by this investigation is expensive work inside the PE loader: exception/unwind markup followed by delay-import markup operating on implausibly large parser-produced thunk lists. The delay-import metadata contains invalid references, but these logged errors do not immediately abort Ghidra. Disabling automatic analysis does not bypass this loader work.

A 120-second supervised PE/no-analysis attempt was stopped at approximately 121.1 seconds without completing import. A separate raw-byte/no-analysis import completed in approximately 14.7 seconds, with the correct byte count and no disassembled instructions. Neither result establishes that Ghidra cannot eventually finish a PE import with other resources or deadlines.

## 1. Artifact identity and confirmed PE metadata

Input: the user-supplied local `Marathon.exe`. SHA-256 before and after the investigation:

```text
3D584888BF1095E0F1711B9172A959EF653D52C8CCBBAA6F1B28D8B0ACA2060D
```

The file matches the supplied digest and the previous report.

| Field | Observed value |
| --- | --- |
| File size | 904,995,408 bytes |
| DOS/PE signatures | Valid `MZ` and `PE\0\0` signatures |
| PE header offset | `0x1D8` |
| Machine | `0x8664`, AMD64 |
| Optional-header magic / size | `0x20B`, PE32+ / `0xF0` bytes |
| COFF characteristics | `0x22` |
| Preferred image base | `0x140000000` |
| SizeOfImage | `0x3ACEF000` = 986,640,384 bytes |
| SizeOfHeaders | `0x600` |
| Entry-point RVA | `0x1CC4AE19`, within the executable .text section |
| Section / file alignment | `0x1000` / `0x200` |
| Section / data-directory counts | 8 / 16 |
| Subsystem | 2, Windows GUI |
| DLL characteristics | `0x8160` |

Two independent readers agreed on architecture, image base/size, section count/names, alignments, and import-directory locations: a bounded Python reader using read-only file handles, and the installed .NET `System.Reflection.PortableExecutable.PEReader`. Neither reader executed the image.

### Sections

Sizes and addresses below are header declarations; an RVA is not a file offset.

| Section | RVA | Virtual size | Raw file offset | Raw size | Characteristics |
| --- | --- | --- | --- | --- | --- |
| .text | `0x1000` | `0x32D9EEBC` | `0x600` | `0x32D9F000` | `0x60000020` |
| .rdata | `0x32DA0000` | `0x859920` | `0x32D9F600` | `0x859A00` | `0x40000040` |
| .data | `0x335FA000` | `0x6C202A1` | `0x335F9000` | `0x1E46600` | `0xC0000040` |
| .pdata | `0x3A21B000` | `0x369198` | `0x3543F600` | `0x369200` | `0x40000040` |
| .vmp0 | `0x3A585000` | `0x6AA3F0` | `0x357A8800` | `0x6AA400` | `0x40000040` |
| _RDATA | `0x3AC30000` | `0x231E0` | `0x35E52C00` | `0x23200` | `0x40000040` |
| .rsrc | `0x3AC54000` | `0x1B77C` | `0x35E75E00` | `0x1B800` | `0x40000040` |
| .reloc | `0x3AC70000` | `0x7E228` | `0x35E91600` | `0x7E400` | `0x42000040` |

All eight raw ranges are inside the file, non-overlapping, and file-aligned. Their mapped extents are non-overlapping, section-aligned, and within SizeOfImage. The aligned highest section end equals SizeOfImage. The section table ends at `0x420`, inside SizeOfHeaders.

The .data section has a virtual tail larger than its file-backed content: `0x4DD9CA1` bytes. A reference into that virtual-only tail is not automatically an invalid image reference. PE loading provides zero-filled storage where virtual size exceeds stored data; the certificate directory instead uses a file offset. These distinctions follow the [Microsoft PE specification](https://learn.microsoft.com/en-us/windows/win32/debug/pe-format).

The section name `.vmp0` is recorded literally. Its name alone does not establish the origin or intent of any transformation.

### Nonempty data directories

| Directory | Declared address | Size | Mapped file offset | Backing |
| --- | --- | --- | --- | --- |
| export | `0x335EDB90` | `0x838C` | `0x335ED190` | .rdata |
| import | `0x335F5F1C` | `0x244` | `0x335F551C` | .rdata |
| resource | `0x3AC54000` | `0x1B77C` | `0x35E75E00` | .rsrc |
| exception | `0x3A21B000` | `0x369198` | `0x3543F600` | .pdata |
| security | `0x35F0FA00` | `0x2850` | `0x35F0FA00` | certificate/file offset |
| base_relocation | `0x3AC70000` | `0x7E228` | `0x35E91600` | .reloc |
| debug | `0x3317FEC0` | `0x54` | `0x3317F4C0` | .rdata |
| tls | `0x3317FF80` | `0x28` | `0x3317F580` | .rdata |
| load_config | `0x330601A0` | `0x140` | `0x3305F7A0` | .rdata |
| iat | `0x32DA0000` | `0x11C8` | `0x32D9F600` | .rdata |
| delay_import | `0x335EAAA0` | `0x320` | `0x335EA0A0` | .rdata |

Architecture, global-pointer, bound-import, CLR, and reserved directory entries are zero. Every nonempty directory's declared extent fits its relevant file/image range and has unambiguous file backing. The certificate range ends exactly at EOF. Certificate structure, Authenticode trust, and PE checksum validity were not evaluated.

These are top-level consistency checks, not proof that every nested directory structure is valid. This investigation inspected import/delay-import records and basic exception-table structure in greater detail; it did not exhaustively validate resources, exports, relocations, debug records, TLS callbacks, or load-configuration substructures.

### Imports and exception metadata

**Ordinary imports:** 28 nonzero descriptors followed by a null descriptor within the declared directory. All DLL names passed the bounded printable-ASCII/termination check. The name and address tables terminated, their counts matched per descriptor, and the name tables contained 541 entries in total. This validates the examined table structure, not availability of the imported libraries.

**Delay imports:** 24 nonzero descriptors followed by a null descriptor within the declared `0x320`-byte directory. All descriptors have attributes `1` with no reserved attribute bits set. Their names contain non-printable/non-ASCII bytes. Each import-name table reaches an invalid name reference at entry index 0–3. The check stops at the first invalid reference rather than interpreting subsequent bytes as valid imports.

All 24 delay-IAT scans reach the end of .data's raw backing without finding a zero entry; only 66–358 slots remain before that boundary, depending on the descriptor. This observation alone does not prove an invalid in-memory IAT because .data has a virtual zero-filled tail. It does make a file-linear scan beyond that boundary unreliable as an image-table count.

**Exception directory:** `0x369198 / 12 = 298,018` x64 runtime-function records. All tested begin/end ranges are ordered, inside the image, and start in executable section space; begin addresses are nondecreasing and unwind references are within the image. These checks do not validate every unwind opcode or function body.

## 2. Classification of the earlier failure

The retained bundle from report 09 was reviewed locally, including Evidence:

`ev_d8efb22705dd6aad66ab09b67afbb631c743cc957316b1e02a20e805e456d75b`.

It records startup elapsed time 330,012 ms, incomplete output, and no confirmed OutOfMemoryError. The log contains an import-start marker but no import-success, auto-analysis-start, or REA bridge-ready marker.

The exact historical thread state was not captured. The evidence places the failure before confirmed auto-analysis/bridge readiness; the controlled run below directly identifies PE loader work.

| Diagnostic | Classification and consequence |
| --- | --- |
| 24 invalid import pointers | PE delay-import name-reference parsing errors. Installed Ghidra source logs the error and returns the partially built thunk list; this particular path does not throw a fatal exception. Imported names/counts are consequently incomplete or unreliable. |
| 24 INT/IAT count mismatches | Explicit consistency warnings; they do not stop import. The logged INT counts include the effects of early parser termination, so they are not trustworthy counts of actual imported functions. |
| IAT counts 447,093–447,385 per descriptor | Parser-produced counts, not established runtime table sizes. Their sum is 10,733,289 across overlapping scans and must not be described as that many distinct imports. |
| More than 100 address segments | An internal AddressMapDB mapping warning, not a claim that the PE has more than 100 sections. The file has eight sections. The warning does not itself abort loading. |
| 330-second provider timeout | REA's startup deadline expired before the import/analysis/bridge lifecycle completed; it is not evidence that a longer deadline will fix the underlying workload. |

The installed Ghidra 12.2 source shows that delay-table scans advance through file bytes, while the observed IAT starts are near the end of .data's raw backing. Such scans continue into subsequent file content rather than observing the virtual zero-filled tail. This explains why the parser counts are dramatically larger than the bounded section-backed checks. The loader then performs markup on those lists. See [DelayImportDescriptor](https://github.com/NationalSecurityAgency/ghidra/blob/Ghidra_12.2_build/Ghidra/Features/Base/src/main/java/ghidra/app/util/bin/format/pe/DelayImportDescriptor.java), [DelayImportDataDirectory](https://github.com/NationalSecurityAgency/ghidra/blob/Ghidra_12.2_build/Ghidra/Features/Base/src/main/java/ghidra/app/util/bin/format/pe/DelayImportDataDirectory.java), and [AddressMapDB](https://github.com/NationalSecurityAgency/ghidra/blob/Ghidra_12.2_build/Ghidra/Framework/SoftwareModeling/src/main/java/ghidra/program/database/map/AddressMapDB.java).

This identifies observable loader behavior and inconsistent metadata; it does not establish deliberate protection, corruption history, or a particular producer.

## 3. Controlled loader-only experiment

The existing official headless launcher was used with:

```text
-readOnly -noanalysis -loader PeLoader
-loader-loadLibraries false -loader-linkExistingProjectLibraries false
```

The run used an explicit 2 GiB Java heap, GC logging, process-memory sampling, a 120-second external budget, and a low-free-memory stop condition. Only the owned Ghidra JVM was queried with JDK diagnostic commands; Marathon was never started or attached to.

| Observation | Result |
| --- | --- |
| ~22.8 s thread sample | PE exception-directory markup creating runtime-function entries |
| ~48.2 s sample | PE exception/unwind datatype markup |
| ~77.6 s sample | `DelayImportDataDirectory.markupThunk`, reached from `PeLoader.load` |
| ~102.6 s sample | Still in delay-import markup, including listing comments/database work |
| Completion | No import-success or auto-analysis-start marker |
| Stop | External diagnostic budget, ~121.1 s; process tree terminated and checked absent |

Thus the sampled bottleneck is **loading/markup**, before automatic analysis. The 24 pointer errors and 24 mismatches reappeared and loading continued past them.

### Memory evidence

- Maximum sampled working set: 2,389,303,296 bytes, about 2.23 GiB.
- Maximum sampled private bytes: 2,414,469,120.
- Minimum sampled free physical memory: 1,522,416 KiB; the low-memory stop condition did not fire.
- 290 completed stop-the-world GC pauses totaled 5,486.439 ms.
- One full compaction took 1,150.019 ms, reducing the logged heap occupancy from 2048 MiB to 939 MiB.
- No OutOfMemoryError was logged.

Allocation and GC costs therefore contributed in this controlled run. Recorded pauses were about 4.5% of wall time, and sampled main-thread stacks showed active loader/database work. This does not exclude concurrent-GC, paging, or other memory costs. It does not establish the previous run's heap usage: that run did not retain comparable telemetry.

### Partial analysis

REA exposes queries only after its Ghidra startup/analysis handshake completes. The previous private runtime directory is no longer present, and no usable partial REA analysis was returned. The controlled PE import also did not complete or produce a validated saved Program. Temporary project files alone are not evidence of a usable analysis.

## 4. Small native-PE validation

A self-authored 1,024-byte PE32+ fixture was generated locally, with one .text section and a six-byte entry function. It has no imports or delay imports and was never executed.

SHA-256:

```text
bba3dd02de6975417ac96ad090aa3898a65ba689e3b303037075e901808227a1
```

REA opened it with Ghidra 12.2. The cold overview call completed in about 14.4 seconds and reported one function, two memory blocks, and image base `0x140000000`. Function inspection returned:

```asm
0x140001000: MOV EAX, 0x2a
0x140001005: RET
```

```c
undefined8 entry(void)
{
  return 0x2a;
}
```

This is Ghidra output for the test fixture, not Marathon code. Evidence IDs:

- Overview: `ev_4709f448be23aeaad4c6aa60a4cd99a99ba4d6dbf04892909e07aa5a794217d5`
- Assembly: `ev_81cb846d9f9115cf2874b383e93671c628516791db905ddd82ebd21ff8f683db`
- Pseudocode: `ev_c6f801d8d4f13133222dd87d422303e244a10d59e9559842c7331d260e32f740`

This confirms the installed MCP-to-Ghidra import, basic analysis, and decompiler path. The minimal fixture does not test complex delay imports or large-image scaling.

Observed versions: REA 7.2.0, Ghidra 12.2, Node.js 24.22.3, Temurin JDK 25.0.5.1. No packages were installed or reinstalled.

## 5. Validated fallback and supported alternatives

### Raw-byte import: successful, with deliberately limited meaning

A separate invocation of the installed official headless launcher used the documented BinaryLoader with:

```text
-readOnly -noanalysis -loader BinaryLoader
-loader-baseAddr 0 -loader-blockName FileBytes
-processor x86:LE:64:default -cspec windows
```

A read-only post-script counted blocks/functions/instructions. The run exited successfully in 14.7 seconds:

| Measurement | Result |
| --- | --- |
| Imported block | FileBytes |
| Start address | 0 |
| Block size | 904,995,408 bytes, matching the complete source file |
| Functions | 0 |
| Decoded instructions | 0 |
| Ghidra result | Import succeeded; import discarded because of readOnly |

This is a **file-offset byte view**, not a correctly mapped PE Program. It supplies no validated RVA relationships, imports, relocations, functions, or decompilation. The architecture selection satisfies BinaryLoader's language requirement; no instructions were decoded. This test used standalone Ghidra, not REA's Windows raw-target path.

Ghidra documents `-readOnly`, `-noanalysis`, loader selection, and BinaryLoader options in its [12.2 headless guide](https://github.com/NationalSecurityAgency/ghidra/blob/Ghidra_12.2_build/Ghidra/RuntimeScripts/support/analyzeHeadlessREADME.md). Disabling analysis affects the post-load analysis stage; it does not suppress PE-directory parsing.

### Options evaluated

| Option | Assessment |
| --- | --- |
| Bounded read-only PE readers | **Validated.** Use for header/section/directory metadata, stopping at bounds or invalid records and preserving uncertainty. Python and .NET agreed here. |
| Ghidra BinaryLoader byte view | **Validated.** Useful for file bytes only, with analysis disabled; no reconstructed PE semantics. |
| Ghidra PE loader with no automatic analysis | **Tested, did not complete within the diagnostic budget.** Loader markup remains expensive. |
| PE loader library controls | Documented and used to disable loading/linking dependencies. They do not skip this executable's own directory processing. |
| PE loader CLI-header/ordinal/debug options | Documented, but no evidence they address the observed delay/exception markup cost. The inspected 12.2 loader/options do not expose a supported skip-delay-import/skip-exception-markup switch. |
| REA disabled-analyzer setting | Applies after import to named auto-analyzers; it does not remove the observed loader stage. |
| Longer timeout or larger heap | Possible future controlled experiments, not verified solutions. No such change was made to the MCP configuration. |
| REA lightweight PE import inspector | Unusable for this file under the advertised 7.2.0 contract: `max_file_bytes` is capped at 536,870,912 bytes, below this file's size. The rejected larger request did not inspect it. |
| Existing Ghidra project/checkpoint through REA | Native Windows REA does not support opening an existing project; owned checkpoint support is Linux/macOS. Moving hosts alone would not establish that the same PE loader issue disappears. |
| IDA provider | REA reports not configured. Not tested or installed. |
| Hopper provider | REA reports unsupported on this Windows host. |
| Kuna provider | REA reports unsupported on native Windows; a supported Linux/macOS setup would be a separate environment and was not tested. |

Loader-option conclusions were checked against the installed source and [PeLoader at the 12.2 release tag](https://github.com/NationalSecurityAgency/ghidra/blob/Ghidra_12.2_build/Ghidra/Features/Base/src/main/java/ghidra/app/util/opinion/PeLoader.java). REA's [Ghidra provider guide](https://github.com/morluto/rea/blob/main/docs/providers/ghidra-provider.md) and [Windows boundary guide](https://github.com/morluto/rea/blob/main/docs/providers/windows-ghidra-p0.md) describe analysis readiness and platform constraints; the live 7.2.0 session supplied the actual provider availability and limitations.

One additional environment issue was verified: standalone Ghidra rejected the current project-directory path because it contains `&`. That attempt stopped before importing. Moving only the scratch project location to a path without that character resolved the launch issue. This is separate from the earlier REA import timeout, which used its own private temporary path.

## 6. Recommendation and remaining uncertainties

Use the existing installation for the successful fixture workflow. For this Marathon file, use bounded PE metadata inspection and, when needed, Ghidra's tested raw-byte/no-analysis view. Preserve the file digest and distinguish file offsets, declared RVAs, virtual-only data, and parser-derived results.

Do not treat the raw import as proof of successful PE import or adopt the delay-IAT counts as real imports. A reliable full PE/function-analysis workflow has **not** been established for this file. Before considering broader analysis, the loader's handling of these directory records would need separate validation on non-proprietary, source-owned examples or an upstream-supported resolution. No patch, custom loader, runtime reconstruction, or protection bypass was attempted.

Still unknown:

- Whether the unchanged file would eventually complete a semantic PE import with a different supported configuration.
- The precise historical 330-second run's stack and memory behavior.
- The provenance and intent of the inconsistent delay-import payloads.
- Complete semantic validity of all PE substructures and the exact match to the research build named in the README.
- Whether any alternative provider would load this file successfully.

## 7. Evidence and preservation

README and docs/01 through docs/09 were read at repository ref `9e0fec8bd361f904aa8ac0b5f0584659cef5dbfc`. Prior memory-layout experiments were not repeated or extended.

Local evidence retained under the investigation's work directories includes bounded PE JSON, independent .NET header output, import/exception checks, the self-authored fixture and generator, REA evidence bundles, installed-source excerpts, and the capped Ghidra logs/GC samples/thread reports. Only this Markdown report is committed.

Marathon was not launched, attached to, modified, reconstructed, or uploaded. No protected player-state, skeleton, anti-cheat, or live-memory functionality was investigated. All owned analysis processes were closed or terminated; the source hash was rechecked after analysis.
