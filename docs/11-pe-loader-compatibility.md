# 11 - PE-loader compatibility investigation

Date: 2026-12-18 UTC  
Scope: offline loader compatibility; independently authored positive controls.

## 1. Result and boundaries

**Ghidra 12.2 successfully imported both small delay-import controls. REA completed normal analysis of the three-import control. Marathon's excessive loader work remains unresolved.**

[Report 09](09-offline-rea-import-assessment.md) and [report 10](10-ghidra-import-diagnostics.md) were read before this investigation. Report 10 establishes that disabling automatic analysis does not eliminate PE-loader exception and delay-import processing. Its native-PE timeout and successful raw-byte import remain the latest observations for Marathon. Marathon was not opened, executed, attached to, modified, or uploaded during this phase. No player-state, skeleton, live-memory, or anti-cheat research was performed.

An upstream issue documents the delay-load INT/IAT count discrepancy, and its warning was incorporated into 12.2. That change is diagnostic, not a demonstrated performance fix. No exact upstream resolution for report 10's excessive import-markup work was verified.

The fixtures below exercise ordinary, bounded delay-import metadata. They intentionally do not recreate the problematic metadata from Marathon or an adverse resource-consumption condition. A malformed fixture intended to reproduce excessive resource consumption was not constructed. Consequently, the requested excessive-markup reproduction remains incomplete; a passing positive control must not be represented as a reproducer or a fix.

## 2. Upstream findings

### Known INT/IAT issue and diagnostic change

[Issue #9375: Delay-load imports: enumeration from IAT vs INT when lengths differ](https://github.com/NationalSecurityAgency/ghidra/issues/9375) addresses differing delay-load table lengths. It was closed on 2026-07-17 with milestone 12.2.

[PR #9379: Warn on delay-load INT/IAT import count mismatch](https://github.com/NationalSecurityAgency/ghidra/pull/9379) merged on 2026-07-17, merge commit 60c227d49446843a5858fce46647231c9091b474. Reviewing the change and the 12.2 source shows that it adds a mismatch warning without replacing the underlying import enumeration. It does not establish a bound on total loader work, skip expensive markup, or demonstrate a remedy for report 10.

This explains why the diagnostic is present in the installed version. It does not prove that report 10 is the same bug in every respect. The original investigation observed both invalid references and large parser-produced lists; this phase did not independently reproduce those adverse conditions.

The relevant implementation can be reviewed in [DelayImportDescriptor.java](https://github.com/NationalSecurityAgency/ghidra/blob/Ghidra_12.2_build/Ghidra/Features/Base/src/main/java/ghidra/app/util/bin/format/pe/DelayImportDescriptor.java), [DelayImportDataDirectory.java](https://github.com/NationalSecurityAgency/ghidra/blob/Ghidra_12.2_build/Ghidra/Features/Base/src/main/java/ghidra/app/util/bin/format/pe/DelayImportDataDirectory.java), and [PeLoader.java](https://github.com/NationalSecurityAgency/ghidra/blob/Ghidra_12.2_build/Ghidra/Features/Base/src/main/java/ghidra/app/util/opinion/PeLoader.java). Delay-import parsing and markup belong to loading, before the optional automatic-analysis phase.

### Related issues with different scope

| Upstream reference | Relevance and limit |
| --- | --- |
| [#2554: historical delay-load support request](https://github.com/NationalSecurityAgency/ghidra/issues/2554), closed with milestone 10.0 | Shows historical work on delay-load support. It is not evidence of a fix for the present performance problem. |
| [#10: slow Windows x86 PE Exception Handling analysis](https://github.com/NationalSecurityAgency/ghidra/issues/10), closed with milestone 9.2 | Concerns automatic analysis. Report 10 sampled exception work inside loading; these phases must not be conflated. |
| [#10088: PE loader and zero VirtualSize sections](https://github.com/NationalSecurityAgency/ghidra/issues/10088), closed with milestone 12.3 | A separate mapping issue. [Development fix 0e66d517](https://github.com/NationalSecurityAgency/ghidra/commit/0e66d51725bcba2c1b7422a0bc23045feb0eb090), dated 2026-11-04, changes NTHeader handling. All eight section VirtualSize values in report 10 are nonzero, so applicability to that case is not demonstrated. |

GitHub issue/PR discovery included delay/import, INT/IAT, DelayImportDescriptor, DelayImportDataDirectory, delay/markup, delay/timeout, delay/hang, PE/slow, and exception/import searches. Broad exception/import results were only partially inspected. Searches were bounded discovery, not an exhaustive proof that no other report exists. No issue was located that conclusively matches the precise delay-markup performance problem observed in report 10.

## 3. Release and development-source comparison

The official [latest release endpoint](https://api.github.com/repos/NationalSecurityAgency/ghidra/releases/latest) reported [Ghidra 12.2](https://github.com/NationalSecurityAgency/ghidra/releases/tag/Ghidra_12.2_build), published 2026-10-22. No newer stable release was available at the time of this check. A future milestone is not a released, supported upgrade.

The 12.2 release tag was compared with development head **795a611813042edadcb77ecf783d031cae70b24d**. The following files had identical contents and Git blob IDs at both revisions:

| Source file, relative to ghidra/app/util | Identical blob SHA |
| --- | --- |
| bin/format/pe/DelayImportDescriptor.java | 1395a92c6c8d9f55a7e89e3098647ccf800370d1 |
| bin/format/pe/DelayImportDataDirectory.java | 39e278de7dc5ea6a0d3de21c579adb0882b6856f |
| opinion/PeLoader.java | 7093e7609a0b0f0df8b90ce6ab085b3305869b73 |

[NTHeader.java at the development head](https://github.com/NationalSecurityAgency/ghidra/blob/795a611813042edadcb77ecf783d031cae70b24d/Ghidra/Features/Base/src/main/java/ghidra/app/util/bin/format/pe/NTHeader.java) differs from release 12.2 in connection with the zero-VirtualSize change discussed above. This is a comparison of selected files, not the complete dependency graph. Development Ghidra was neither built nor tested, and these comparisons cannot rule out effects from other changed code.

There is therefore no verified upgrade recommendation that resolves the specific loader issue. No software was installed or reinstalled.

## 4. Independently authored fixtures

### Construction and scope

Appendix A contains the complete generator. It uses Python's standard library and no proprietary input. Both outputs are 2,048-byte PE32+ AMD64 metadata controls, with:

- Image base 0x140000000, SizeOfImage 0x4000, section/file alignments 0x1000/0x200.
- Three non-overlapping sections: .text, .rdata, .data at RVAs 0x1000, 0x2000, 0x3000.
- A delay directory at RVA 0x2000, size 64, containing one RVA-based descriptor and its null terminator.
- Fictional DLL fixture.dll, with either alpha or alpha/beta/gamma as imported names.
- Matching, null-terminated INT and IAT entries, ordinary file-backed names and tables, and a writable zero-initialized module-handle slot.
- An optional unload-IAT copy in the three-import variant; no bound-IAT.
- A trivial entry point and unused local stubs. No exception directory.

These are metadata fixtures, not implementations of Windows delay-load runtime helpers. The fictional DLL is not provided and the import stubs are never called. Successful parsing is not a claim that the files implement functioning runtime delay loading. Neither fixture was executed.

| Fixture | SHA-256 |
| --- | --- |
| valid-delay-1.exe | 0027cc1daafe31233a8b95547e978518e77b09dd4a621593a4f90b64e80a3c53 |
| valid-delay-3.exe | 8e8d9f063b3446d7ac9ad4503d3c1858097448da07336fb29297c8315822c6fd |

Hashes were confirmed unchanged after testing. Structural inspection found aligned, file-contained section ranges and a terminated delay descriptor list with mapped metadata references. These small controls do not model Marathon's section sizes, exception data, or problematic delay descriptors.

### Direct Ghidra PE-loader tests

Environment: installed Ghidra 12.2, Java 25.0.5.1, Windows. Each fixture was imported in a separate headless invocation with:

- PE loader explicitly selected.
- Read-only import and automatic analysis disabled.
- Loading dependent libraries and linking existing project libraries disabled.
- 512M maximum Java heap.
- A 45-second external process deadline.
- The read-only post-import checker in Appendix B.

The launcher ran hidden, with stdout/stderr redirected to local scratch logs. Scratch paths excluded the ampersand in the project workspace path because Ghidra rejected that project-path form. Each run completed naturally; the supervisor did not need to terminate either run.

| Observation | One import | Three imports |
| --- | --- | --- |
| Wall time, including launcher/startup/script overhead | 8.297 seconds | 6.479 seconds |
| Process exit code | 0 | 0 |
| Import-success message | Present | Present |
| Checker COMPAT_PASS=true | Present | Present |
| Descriptor data type | ImgDelayDescr | ImgDelayDescr |
| External names in fixture.dll namespace | alpha | alpha, beta, gamma |
| Memory blocks | 4 | 4 |
| Disassembled instructions with noanalysis | 0 | 0 |
| Invalid-import-pointer diagnostics | 0 | 0 |
| INT/IAT mismatch warnings | 0 | 0 |
| More-than-100-address-segments warnings | 0 | 0 |
| Additional imported files | 0 | 0 |

These are single-run observations, not benchmarks. The three-import result being faster does not imply inverse scaling. Startup and script overhead are included. Neither control reproduced excessive import markup.

The checker only reads the Program, enumerates external symbols, inspects the descriptor and prints counts. It does not create functions, disassemble bytes, or repair metadata. Ghidra performed its ordinary internal import work, and read-only mode discarded the imported Program instead of saving it.

### REA complete-analysis control

REA 7.2.0 opened valid-delay-3.exe through its Ghidra provider and returned a successful binary overview after normal analysis. The overview reported:

- Image base 0x140000000.
- Four blocks: Headers, .text, .rdata, .data.
- Four procedures and one string.

Overview evidence ID: ev_b2c793c952a46eb4e86a4ac089031cb392d6c1b5fd9fc061a962672e2c7d4d91.

This verifies that the REA integration and Ghidra provider can complete the normal workflow for this control. It is not a function-by-function correctness audit and does not establish that Marathon can complete the same workflow.

Evidence was exported locally. The fixture was closed and the investigation reset with evidence preserved. The final REA session reported no open target and no pending cleanup; no owned test-analysis processes remained.

### Independent lightweight reader

The already installed pefile 2024.8.26 library parsed the delay directory of each fixture with fast loading and explicit directory selection. It recovered fixture.dll and the same expected names. Both warning lists were empty.

This independently checks ordinary metadata interpretation. It does not validate an executable runtime or demonstrate that pefile can process the problematic Marathon directory safely and completely. No new library was installed. See the [pefile API documentation](https://pefile.readthedocs.io/en/latest/modules/pefile.html) for selective directory parsing.

## 5. Supported configurations and alternatives

The official [headless documentation](https://github.com/NationalSecurityAgency/ghidra/blob/Ghidra_12.2_build/Ghidra/RuntimeScripts/support/analyzeHeadlessREADME.md) and installed launcher documentation distinguish importing from automatic analysis:

| Option or approach | Supported purpose | Limit for this investigation |
| --- | --- | --- |
| -noanalysis | Disable automatic analysis after import | Does not skip PE parsing, data-directory markup, or internal Program construction. |
| -readOnly | Discard changes rather than save an imported/processed Program | Does not eliminate internal database work during loading. |
| -loader-loadLibraries false | Avoid importing dependent libraries | Does not disable the target's own import-table parsing. |
| -loader-linkExistingProjectLibraries false | Avoid linking existing project libraries | Does not address the target's delay metadata. |
| Explicit -loader PeLoader | Select PE semantics | The loader still processes PE directories. |
| Larger heap or longer external deadline | Change available resources | No verified remedy; neither was used to claim resolution. |
| Raw-byte import | Obtain a byte view; report 10 already verified it | Does not itself establish PE virtual mappings, function boundaries, or semantic analysis. |
| Selective header/section readers | Inspect declared structure with bounded reads | Not a substitute for a complete mapped native analysis. |

The exposed 12.2 PE-loader options reviewed include library loading/linking and depth controls, labels/anchors, ordinal lookup, CLI-header parsing, and debug-line handling. No documented option was found to skip delay-import or exception-directory markup independently. This is an observation about the reviewed interface, not a claim that every internal extension point was exhaustively audited.

REA's current Ghidra workflow exposes a target after its normal analysis completes. It is not a substitute for a direct headless loader-only experiment when that earlier phase is under investigation.

Other legitimate providers were evaluated for availability, not installed or benchmarked:

| Provider/tool | Observed availability | Conclusion |
| --- | --- | --- |
| Ghidra through REA | Available and passed fixture control | Working installation; executable-specific compatibility remains open. |
| IDA through REA | Not configured | No compatibility result; a licensed, approved installation would be a separate evaluation. |
| Hopper through REA | Unsupported on this Windows host | Not a local alternative in the current environment. |
| Kuna through REA | Unsupported on native Windows in the current configuration | Requires a different supported host; untested. |
| pefile | Already installed; controls parsed successfully | Useful for selective metadata inspection, not a native decompiler/provider replacement. |

No alternative native provider was verified to solve the issue. Installing or moving to one would require a separate approved environment change.

## 6. Recommended next steps and uncertainty

1. Continue the established read-only structural workflow for headers, sections, and explicitly bounded metadata. Keep RVA, VA, and file-offset views distinct. Preserve hashes and record unsupported or invalid references without assigning intent.
2. Use the controls in this report as a baseline when evaluating an officially released loader change. Keep current installation and control results intact.
3. Track #9375/#9379 for the known diagnostic behavior and relevant future PE-loader changes. Do not treat the existing mismatch warning or the unrelated zero-VirtualSize fix as a performance remedy.
4. If an upstream discussion is pursued, supply these independently authored positive controls, the non-proprietary environment details, and a concise stage-level summary from report 10. Explicitly state that the performance problem has no independent reproducer here. No issue, comment, attachment, or message was posted by this investigation.
5. Evaluate another supported native provider only after approval for any required installation or host change, first against these controls. Do not promise Marathon compatibility before observing it.

| Statement | Status |
| --- | --- |
| Ordinary delay imports can complete in this Ghidra installation | Independently verified with two controls |
| REA can finish its normal workflow on the three-import control | Independently verified |
| The INT/IAT mismatch diagnostic is associated with a known upstream change | Verified against issue, PR and release source |
| Disabling automatic analysis skips all PE-loader work | False; contradicted by documented staging and prior evidence |
| A newer stable Ghidra release resolves the problem | Not established; latest stable checked was 12.2 |
| The selected development delay-loader files contain a newer fix | No; selected files were unchanged at the pinned head |
| The exact excessive-markup condition was reproduced independently | No |
| Marathon successfully completed a native PE import in this phase | Not tested; report 10 remains unresolved |
| Invalid metadata establishes deliberate protection or malicious intent | Not established |
| Another native provider resolves the problem | Untested |

Only this Markdown report is committed. Its fixture source is included below so the controls can be regenerated without distributing binaries. Fixture outputs, logs, REA evidence bundles, and structural JSON remain local scratch artifacts. No proprietary binary or large diagnostic dump is included.

## Appendix A - Complete positive-control generator

Save as make_valid_delay.py. Run it with an output directory argument. It generates only the two small metadata controls described above.

```python
"""Create two small, well-formed delay-import metadata fixtures. Never execute them."""
import hashlib
import json
import struct
import sys
from pathlib import Path

out = Path(sys.argv[1]); out.mkdir(parents=True, exist_ok=True)
manifest = []
for count in (1, 3):
    b = bytearray(0x800)
    base = 0x140000000
    def put(offset, fmt, *values):
        struct.pack_into('<' + fmt, b, offset, *values)
    b[:2] = b'MZ'; put(0x3c, 'I', 0x80); b[0x80:0x84] = b'PE\0\0'
    put(0x84, 'HHIIIHH', 0x8664, 3, 0, 0, 0, 0xf0, 0x23)
    o = 0x98
    put(o, 'H', 0x20b)
    put(o+4, 'III', 0x200, 0x400, 0)
    put(o+16, 'IIQII', 0x1000, 0x1000, base, 0x1000, 0x200)
    put(o+40, 'HH', 6, 0); put(o+48, 'HH', 6, 0)
    put(o+56, 'IIIHH', 0x4000, 0x200, 0, 3, 0x100)
    put(o+72, 'QQQQII', 0x100000, 0x1000, 0x100000, 0x1000, 0, 16)
    put(o+112+13*8, 'II', 0x2000, 64)
    for i, (name, rva, raw, flags) in enumerate([
        (b'.text', 0x1000, 0x200, 0x60000020),
        (b'.rdata', 0x2000, 0x400, 0x40000040),
        (b'.data', 0x3000, 0x600, 0xc0000040),
    ]):
        s = o+0xf0+i*40
        b[s:s+8] = name.ljust(8, b'\0')
        put(s+8, 'IIIIIIHHI', 0x200, rva, 0x200, raw, 0, 0, 0, 0, flags)
    b[0x200:0x206] = bytes.fromhex('b8 2a 00 00 00 c3')
    # All descriptor/table terminators are in ordinary file-backed storage.
    unload = 0x3050 if count == 3 else 0
    put(0x400, '8I', 1, 0x2040, 0x3000, 0x3010, 0x2080, 0, unload, 0)
    b[0x440:0x44c] = b'fixture.dll\0'
    names = ['alpha', 'beta', 'gamma'][:count]
    for i, name in enumerate(names):
        name_rva = 0x20c0+0x10*i
        name_raw = 0x4c0+0x10*i
        encoded = name.encode('ascii')+b'\0'
        put(name_raw, 'H', 0)
        b[name_raw+2:name_raw+2+len(encoded)] = encoded
        put(0x480+8*i, 'Q', name_rva)
        stub_rva = 0x1010+0x10*i
        stub_raw = 0x210+0x10*i
        b[stub_raw:stub_raw+3] = bytes.fromhex('31 c0 c3')
        put(0x610+8*i, 'Q', base+stub_rva)
        if unload: put(0x650+8*i, 'Q', base+stub_rva)
    assert len(b) == 2048
    path = out/f'valid-delay-{count}.exe'
    path.write_bytes(b)
    manifest.append(dict(file=path.name, bytes=len(b), imports=names,
        unload_table=bool(unload), sha256=hashlib.sha256(b).hexdigest()))
(out/'manifest.json').write_text(json.dumps(manifest, indent=2)+'\n')
print(json.dumps(manifest, indent=2))
```

## Appendix B - Read-only Ghidra checker and reproduction

Save the following as CheckDelayMetadata.java in the script directory.

```java
import java.util.TreeSet;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Data;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolIterator;

public class CheckDelayMetadata extends GhidraScript {
    @Override
    public void run() throws Exception {
        TreeSet<String> names = new TreeSet<>();
        SymbolIterator symbols = currentProgram.getSymbolTable().getExternalSymbols();
        while (symbols.hasNext()) {
            Symbol symbol = symbols.next();
            if (symbol.getParentNamespace().getName().equalsIgnoreCase("fixture.dll")) {
                names.add(symbol.getName());
            }
        }
        Data descriptor = getDataAt(toAddr(0x140002000L));
        println("COMPAT_DESCRIPTOR=" + (descriptor == null ? "missing" : descriptor.getDataType().getName()));
        println("COMPAT_EXTERNAL_NAMES=" + names);
        println("COMPAT_MEMORY_BLOCKS=" + currentProgram.getMemory().getBlocks().length);
        println("COMPAT_INSTRUCTIONS=" + currentProgram.getListing().getNumInstructions());
        int expected = Integer.parseInt(getScriptArgs()[0]);
        TreeSet<String> expectedNames = new TreeSet<>();
        expectedNames.add("alpha");
        if (expected == 3) { expectedNames.add("beta"); expectedNames.add("gamma"); }
        if (descriptor == null || !names.equals(expectedNames)) {
            throw new IllegalStateException("Fixture delay metadata did not match expectations");
        }
        println("COMPAT_PASS=true");
    }
}
```

The following PowerShell example uses placeholder installation and scratch paths. Point the launcher at the already installed Ghidra; do not install another copy. Keep the scratch path free of an ampersand. Generate the controls and run each import with the expected name count:

```powershell
$fixtureRoot = 'C:\PECompat'
$ghidraLauncher = 'C:\path\to\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat'
New-Item -ItemType Directory -Force -Path $fixtureRoot | Out-Null
python .\make_valid_delay.py $fixtureRoot
Copy-Item -LiteralPath .\CheckDelayMetadata.java -Destination $fixtureRoot
$env:GHIDRA_HEADLESS_MAXMEM = '512M'
foreach ($count in @(1, 3)) {
    $projectRoot = Join-Path $fixtureRoot "projects-$count"
    New-Item -ItemType Directory -Force -Path $projectRoot | Out-Null
    $fixturePath = Join-Path $fixtureRoot "valid-delay-$count.exe"
    & $ghidraLauncher $projectRoot fixture -import $fixturePath -readOnly -noanalysis -loader PeLoader -loader-loadLibraries false -loader-linkExistingProjectLibraries false -scriptPath $fixtureRoot -postScript CheckDelayMetadata.java $count
}
```

This is the functional headless invocation, not the full process supervisor. The measured runs additionally used a hidden process, isolated user-home/temp directories, redirected logs, and a 45-second deadline that would terminate only the owned process tree. Neither run reached that deadline. Do not run the generated .exe files.

For an independent check using the already installed pefile:

```python
import pefile
from pathlib import Path

for path in sorted(Path(r"C:\PECompat").glob("valid-delay-*.exe")):
    pe = pefile.PE(str(path), fast_load=True)
    pe.parse_data_directories(
        directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT"]]
    )
    print(path.name)
    for entry in pe.DIRECTORY_ENTRY_DELAY_IMPORT:
        print(entry.dll, [item.name for item in entry.imports])
    print(pe.get_warnings())
    pe.close()
```

Expected names are alpha for valid-delay-1.exe and alpha, beta, gamma for valid-delay-3.exe, with empty pefile warning lists and COMPAT_PASS=true in both Ghidra checker outputs.
