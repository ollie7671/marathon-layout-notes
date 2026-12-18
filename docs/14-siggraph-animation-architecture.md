# 14 - SIGGRAPH 2014 animation architecture: primary-source access assessment

Date: 2026-12-18 UTC  
Baseline: [report 13 at commit 08bdb9d](https://github.com/ollie7671/marathon-layout-notes/blob/08bdb9d7e0040ecf24594d10b2e7716d91b5fab2/docs/13-tiger-engine-architecture-atlas.md), blob 2e8321ba5c24f82944e1f4b0d078fd386b5e9f8f.

## Outcome

**No deck body became accessible during this bounded investigation. No new slide-supported architectural relationship was established.**

The official course page remains readable and links to all three requested presentations. Direct HTTPS downloads timed out; HTTP downloads were reset. The Internet Archive availability API returned capture records for all three original URLs, but fetching those captures returned HTTP 429 and HTML error bodies. A bounded public mirror search did not produce an inspectable copy.

The useful new result is a set of specific archive capture locators and a precise distinction between discoverable primary-source metadata and inaccessible primary-source content. Diagram 2 in report 13 must retain its inferred edges. This report is an evidence-status addendum, not a reconstructed slide narrative.

## 1. Sources and provenance

The [official course page](https://advances.realtimerendering.com/destiny/siggraph2014/animation/index.html), Course and Syllabus sections, identifies the course as a Bungie SIGGRAPH 2014 presentation held on 12 August 2014. Its syllabus identifies the following speakers and links. These are historical Destiny sources; they do not document Marathon's current implementation.

| ID | Presentation and author | Original source | Archive locator returned by the availability API |
| --- | --- | --- | --- |
| A | Action System — Tam Armstrong | [Original PPTX](https://advances.realtimerendering.com/destiny/siggraph2014/animation/bungie_action_system_siggraph_2014_web_ready.pptx) | [Capture 2024-12-16 06:55:27 UTC](https://web.archive.org/web/20241216065527/https://advances.realtimerendering.com/destiny/siggraph2014/animation/bungie_action_system_siggraph_2014_web_ready.pptx) |
| R | Destiny's Runtime Animation Rig — Tam Armstrong | [Original PPTX](https://advances.realtimerendering.com/destiny/siggraph2014/animation/bungie_runtime_rig_siggraph_2014_web_ready.pptx) | [Capture 2026-10-16 01:17:20 UTC](https://web.archive.org/web/20261016011720/https://advances.realtimerendering.com/destiny/siggraph2014/animation/bungie_runtime_rig_siggraph_2014_web_ready.pptx) |
| L | Animation Layers — Joe Spataro | [Original PPTX](https://advances.realtimerendering.com/destiny/siggraph2014/animation/animation_layers_in_destiny_siggraph_2014_public.pptx) | [Capture 2026-10-16 01:35:19 UTC](https://web.archive.org/web/20261016013519/https://advances.realtimerendering.com/destiny/siggraph2014/animation/animation_layers_in_destiny_siggraph_2014_public.pptx) |

**Inspection depth:** course HTML and its link targets; archive availability JSON; HTTP response metadata and error bodies. No presentation slide text, notes, diagrams, embedded media or rendered slide was inspected. No slide count, slide numbering convention, PPTX checksum or file completeness was established.

The archive timestamps are capture metadata, not publication or revision dates. The API reported a closest snapshot with status 200 and available=true for each URL. That is an archive-index assertion, not a successful retrieval in this investigation and not an independently verified faithful copy. Its returned replay URLs used HTTP; the fetches used the same archive host/path over HTTPS.

## 2. Bounded retrieval record

Requests used ordinary curl GETs, followed redirects, retained response headers where applicable, and did not use credentials, proxy rotation, alternate identities, access-control workarounds or software installation. Local intermediate response files are excluded from the repository commit.

| Attempt | A: Action System | R: Runtime Rig | L: Layers | What this establishes |
| --- | --- | --- | --- | --- |
| Original HTTPS URL, one request each | curl error 28; timeout after 10.013 s | curl error 28; timeout after 10.004 s | curl error 28; timeout after 10.007 s | Each reported HTTP 000, zero bytes and no response headers. HTTP 000 is curl's no-status placeholder, not a server response. |
| Official course-page link through web retrieval tool | Not accessible via this tool | Not accessible via this tool | Not accessible via this tool | No deck content. The tool did not supply a meaningful HTTP status or distinguish unsupported format from network failure. |
| Original URL over HTTP, one request each | curl error 56; connection reset | curl error 56; connection reset | curl error 56; connection reset | Each reported HTTP 000 and zero bytes. No server-side explanation was obtained. |
| Internet Archive availability API, one request each | HTTP 200; 406-byte JSON | HTTP 200; 402-byte JSON | HTTP 200; 414-byte JSON | Index records contained the capture locators above. |
| HTTPS replay of the returned capture, one request each | HTTP 429; 162-byte HTML | HTTP 429; 162-byte HTML | HTTP 429; 162-byte HTML | These were error pages, not PowerPoint packages. No replay retry followed. |

The three replay responses carried a Date header of 18 December 2026, 21:39:10 GMT. Their bodies identified a Too Many Requests response; the headers did not provide Retry-After. The reason for the rate limit, its scope and its duration are unknown.

### Request settings and reproducibility

Original HTTPS requests used a 10-second connection limit and 25-second overall limit. Original HTTP requests used 8 and 20 seconds. Availability requests used 8 and 20 seconds; replay requests used 10 and 45 seconds. No request used curl's insecure-TLS option.

Representative command, replacing the placeholder with one of the exact URLs above:

```powershell
curl.exe --location --connect-timeout 10 --max-time 25 --dump-header response.headers.txt --output response.body --write-out "HTTP=%{http_code} bytes=%{size_download} effective=%{url_effective}" "<original-HTTPS-URL>"
```

For archive discovery, the request endpoint was:

```text
https://archive.org/wayback/available?url=<percent-encoded-original-HTTPS-URL>
```

For example: [Action System availability query](https://archive.org/wayback/available?url=https%3A%2F%2Fadvances.realtimerendering.com%2Fdestiny%2Fsiggraph2014%2Fanimation%2Fbungie_action_system_siggraph_2014_web_ready.pptx). The equivalent queries used the R and L original URLs. These query results can change; the table records what this run observed.

**Diagnostic limits:** connection timeout/reset does not identify whether the origin, routing, filtering or another network condition caused the failure. A readable indexed course page does not prove that a fresh local connection to the deck host works. None of these observations establishes that Bungie removed the decks, that the packages are corrupt, or that the presentations contain no relevant information.

### Public mirror search

Searches covered exact filenames, shortened filename stems, presentation titles and speaker names, PDF/PPTX variants, GitHub, SlideShare and SlidePlayer. They returned the official page, references to it, secondary commentary and unrelated results; no faithful inspectable slide copy was established. Search-engine coverage is incomplete, so this is not a claim that no mirror exists.

The [Game Anim announcement](https://www.gameanim.com/2015/02/19/destinys-runtime-animation-rig-2/) was retrieved locally with HTTP 200. Inspection of relevant links found the original course-page URL, not an independent PPTX or PDF mirror.

Search results also exposed a [community architecture summary](https://projectsunrise.dev/docs/destiny-1/actors-and-ai/). It was not an inspected reproduction of the original slides. Its technical claims were not adopted as Bungie slide evidence, and its game-analysis material was not investigated.

After the direct, alternate-protocol, archive and mirror checks above, retrieval stopped. No repeated archive requests or broader game research were used to fill the gap.

## 3. Evidence table and slide-reference status

**Verified** means directly supported by the inspected source or observed response. **Inferred** means an engineering interpretation. **Unknown** means the requested evidence was not obtained. An unavailable slide reference is explicitly recorded rather than fabricated.

| ID | Status | Finding or question | Exact inspected locator / slide reference | Architectural implication |
| --- | --- | --- | --- | --- |
| E01 | Verified | A, R and L are distinct named course topics with the stated speakers. | Official course page, Syllabus entries at 02:40, 03:20 and 03:40. **These are schedule times, not video timestamps or slide numbers.** | Supports topic membership only. |
| E02 | Verified | The official page links each topic to the original PPTX URL in section 1. | Official course page, the three Syllabus slide links | Establishes source provenance, not deck contents. |
| E03 | Verified | Archive index records exist for each requested URL. | Availability JSON: archived_snapshots.closest; timestamps in section 1 | Supplies future retrieval leads; not architectural evidence. |
| E04 | Unknown | What A explicitly says about action requests, continuity, controllers and animation interfaces | A: **slide reference unavailable; deck not retrieved** | No action-to-controller edge can be promoted. |
| E05 | Unknown | What R explicitly says about rig inputs, skeleton definitions and pose outputs | R: **slide reference unavailable; deck not retrieved** | No input type, solver order or output representation verified. |
| E06 | Unknown | What L explicitly says about layer composition and its relationship to rig solving | L: **slide reference unavailable; deck not retrieved** | No layer-to-rig ordering verified. |
| E07 | Unknown | Whether any deck specifies state ownership, allocation or lifetime | A/R/L: **slide references unavailable** | Cannot establish a persistent owner or resource lifetime. |
| E08 | Unknown | Whether diagrams reveal scheduling or shared resources beyond their text | A/R/L: **visual inspection unavailable** | No diagram arrows, legends or containment semantics were reconstructed. |

This table deliberately contains no purported slide-supported claim. Text extraction and visual inspection could not start because no valid presentation file was obtained. An HTML error saved with a .pptx suffix was not treated as a deck.

## 4. Comparison with report 13, Diagram 2

The baseline was read at the specified commit. Its solid branches establish course-topic membership; its lower arrows are explicitly conceptual. The present result changes none of those confidence labels.

| Diagram 2 relationship | Baseline status | Status after this investigation | Evidence needed to change it |
| --- | --- | --- | --- |
| Course → Action System / Animation Layers / Runtime Rig | Verified topic membership | Verified, reconfirmed by E01 | Already supported; not a runtime call graph |
| Action System → controller / continuity state | Inferred | Still inferred | A slide or notes defining the coordination interface and the meaning of controller |
| Controller → layers | Inferred | Still inferred | Explicit description of who selects/updates layers and what state is retained |
| Layers → runtime rig | Inferred | Still inferred | Documented data flow and evaluation order, including any exceptions |
| Skeleton definition → runtime rig | Inferred | Still inferred | Defined rig/skeleton input relationship; resource association alone would not establish ownership |
| Runtime rig → evaluated pose | Inferred | Still inferred | Explicit output semantics and coordinate/reference conventions |
| Concrete owners, classes and persistence | Unknown | Still unknown | Source statements about creation, sharing, retention and destruction |

**Interpretation:** course presentation order must not be used as evidence of execution order. Even a future input/output diagram would not, by itself, establish ownership or allocation lifetime.

### Corrections and clarifications to the atlas

No factual architectural correction is justified by the newly obtained material. Report 13's limited inspection disclosure remains accurate; no inferred edge should become solid.

This addendum improves its source-access record: archive-index captures are now identified, but their bodies were inaccessible here. Report 13 itself is preserved as the historical baseline. Only report 14 is committed.

## 5. Persistent state, resources, generation and scheduling

The requested investigation remains unresolved at the following specific boundaries:

| Subject | What cannot yet be answered from these decks |
| --- | --- |
| Persistent animation state | Which values survive updates, where they reside, or when they reset |
| Skeleton resources | Whether definitions are shared, streamed, referenced or owned by a particular instance |
| Pose generation | Whether outputs are controls, local transforms, world transforms, deformation data or multiple products |
| Evaluation scheduling | Update order, job granularity, synchronization, publication and consumer completion |
| Ownership and lifetime | Who creates/releases controller or rig instances and what keeps inputs/outputs valid |

These are access-limited unknowns, not findings that the presentations omit the subjects. The broader sources already cited in report 13 remain separate evidence; their statements cannot be reassigned to an unseen 2014 slide.

## 6. Recommendation and stopping condition

Do not repeat this retrieval batch immediately. The next useful trigger is an accessible original file, successful archive replay after the service is available, or a public copy with checkable provenance.

Once such a file is available, a bounded follow-up should:

1. Record source/capture URL, file hash, slide count and whether notes/media are present.
2. Extract slide text in presentation order and inspect relevant rendered diagrams.
3. Cite both slide ordinal and printed slide number where they differ.
4. Replace only the specific inferred edges supported by those slides, recording ownership/lifetime separately from data flow.

No new software or proprietary executable access is needed for the current result. If the source remains inaccessible, retain the unknowns rather than repeat unsuccessful requests indefinitely.

## What This Research Cannot Establish About Marathon

Historical presentation metadata cannot establish current classes, component owners, resource layouts, offsets, pointer chains, handle encodings, pose formats or runtime scheduling. No such details were inferred.

No Marathon execution, executable inspection, PE import, live-memory access, decoder experiment, protection work, proprietary upload or software installation occurred. The investigation used public research pages and ordinary retrieval attempts only.

**Completion criterion met through the documented evidence-unavailable outcome:** original and archive sources were located, failures were classified, mirror discovery was bounded, and the atlas comparison preserves the unresolved relationships.
