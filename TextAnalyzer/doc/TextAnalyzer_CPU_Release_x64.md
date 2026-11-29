# TextAnalyzer CPU Profile — Release x64 {#textanalyzer_cpu_release_x64}

## Summary

The CPU Usage capture identifies formatted word extraction (`stream >> word`)
as the dominant CPU cost of this workload. `std::operator>>` accounts for
90.40% of the process CPU samples, including its callees. Internal stream
preparation and locale-related synchronization account for a substantial part
of that cost. These observations identify candidates for experiments; they do
not establish a speedup or quantify time spent waiting for locks.

No production algorithms were changed as part of this analysis.

## Capture and workload

- Analysis date: 29 November 2026.
- Tool: Visual Studio Community 2022, Performance Profiler, CPU Usage.
- Build: Release, x64, with matching program symbols available.
- Saved capture: `TextAnalyzer_CPU_Release_x64.diagsession`, alongside this document.
- Evidence: user-provided Functions, Caller/Callee, source attribution, and timeline screenshots.
- Selected session: process ID 21520; process total displayed as 69688 CPU units.
- Timeline screenshot: diagnostic session duration 28.999 seconds.

The earlier screenshot with PID 12252 and duration 34.234 seconds belongs to a
different run and is excluded from the numerical conclusions below. The binary
capture has not been independently parsed for this report. CPU units are quoted
as displayed by the tool and are not interpreted as milliseconds or call counts.
Hardware details and the exact Visual Studio version were not recorded.

The configuration inspected in `RunConfig.h` is:

| Setting | Value |
|---|---:|
| `PROFILER_RUN_TESTS` | 1 |
| Other test suites | 0 |
| `PROFILER_TEXT_LINES` | 100000 |
| `PROFILER_ITERATIONS` | 20 |
| `PROFILER_THREADS` | 3 |

The workload generates 1,500,000 words in memory, with three sentences per line,
balanced sentiment, and up to 4096 numbered tokens. One TextAnalysisSystem is
reused for a warm-up iteration and 20 further iterations. Each iteration calls
TextAnalysisSystem::analyzeText(), validates the results, and calls
TextAnalysisSystem::generateReport(). Reports are consumed through their sizes
rather than printed in full. Iteration results are released between iterations.

The test's printed elapsed time excludes text construction, system construction,
warm-up, and system destruction. A full-process profiler capture also includes
those phases. The timeline duration must not be substituted for the test's timed
loop. File I/O and batchProcess are not exercised by this workload.

## How to interpret the percentages

The timeline labelled **CPU (% of all processors)** measures process CPU use
relative to the combined capacity of the machine's logical processors.

The function table instead distributes the captured process CPU work:

- **Total CPU** includes the selected function and its callees.
- **Self CPU** is attributed to the function itself in the profiler's resolved stacks.
- Percentages use the captured process CPU total as their denominator.
- Parent and child costs overlap and must not be added together.
- CPU work across multiple threads is not elapsed wall-clock time.

For example, `25797 / 69688 * 100` is approximately 37.02%. This means that
readability analysis and its callees account for that share of process CPU work;
it does not mean 37.02% utilization of the entire computer.

## Results

| Function | Total CPU units | Total CPU | Self CPU |
|---|---:|---:|---:|
| `std::operator>>` for strings | 62996 | 90.40% | 5.51% |
| `ReadabilityAnalyzer::analyze` | 25797 | 37.02% | 0.26% |
| `WordFrequencyAnalyzer::analyze` | 21983 | 31.54% | 0.30% |
| `SentimentAnalyzer::analyze` | 21834 | 31.33% | 1.51% |
| `std::use_facet<std::ctype<char>>` | 20388 | 29.26% | 0.67% |

Most analyzer cost is therefore attributed to called code rather than the
analyzer function bodies themselves. The three analyzer totals are similar,
with readability accounting for the largest share.

### Formatted extraction

The Caller/Callee view for `std::operator>>` attributes the following contributions
to its callers, as percentages of the whole process CPU total:

| Caller | CPU units contributed | Process CPU share |
|---|---:|---:|
| `ReadabilityAnalyzer::analyze` | 23521 | 33.75% |
| `WordFrequencyAnalyzer::analyze` | 19746 | 28.33% |
| `SentimentAnalyzer::analyze` | 19729 | 28.31% |

Together these account for approximately 90.40%, allowing for rounding.
The optimized source view attributes 43.48% to the stream sentry construction
line and 42.32% to the line involving `getloc()` and `use_facet`. These are
inclusive line attributions, not additional independent costs.

### Resolved library functions

After enabling Microsoft Symbol Servers and searching all module symbols,
previously unnamed `msvcp140` addresses were resolved:

| Function | Total CPU | Self CPU |
|---|---:|---:|
| `std::basic_istream<...>::_Ipfx` | 43.14% | 43.14% |
| `std::_Lockit::_Lockit` | 20.21% | 20.21% |
| `std::ios_base::getloc` | 6.87% | 6.87% |
| `std::locale::facet::_Decref` | 3.33% | 3.33% |

`_Ipfx` belongs to stream input preparation. The `_Lockit` Caller/Callee view
shows `std::use_facet<std::ctype<char>>` as its caller, accounting for all 14087
units (20.21%) attributed to that constructor in this view. The displayed runtime
source acquires an internal library lock.

This supports investigating locale and stream synchronization overhead. It does
**not** prove that 20.21% of elapsed time was spent blocked, nor establish the
amount of contention among the three workers. CPU sampling does not directly
measure off-CPU waiting. The view's "Bottom of call stack" means no deeper calls
are displayed there; it is not proof that the implementation calls nothing.

The 20.09% source attribution beside a closing brace is a mapping artifact of
optimized code, not work performed by the brace. Some `ucrtbase.dll` addresses
remain unresolved, so the library-level breakdown is not complete.

### Readability analysis

The source view attributes these process CPU shares to the following lines:

| Operation | Process CPU share |
|---|---:|
| `countWords(text)` | 26.94% |
| Extraction in the syllable-counting loop | 6.99% |
| `countSyllables(word)` call | 2.39% |
| `countSentences(text)` | 0.60% |

These approximately account for the function's 37.02% total. Small differences
from function-level values can result from rounding and optimized source mapping.
Readability currently extracts words once to count them and again to count syllables.

## Conclusions and proposed experiments

1. **Prioritize formatted token extraction.** Its inclusive CPU share is the
   strongest observed hotspot. Any alternative must preserve existing handling
   of whitespace, punctuation, case normalization, and analysis results.
2. **Test combining readability word and syllable counting.** This would remove
   one token-extraction pass. It is a proposed optimization, not a measured gain.
3. **Compare one worker against three.** Keep the text, iteration count, build,
   and machine conditions unchanged. Record repeated wall-clock measurements
   and CPU profiles before concluding whether parallel execution helps.
4. **Investigate synchronization only with appropriate evidence.** Lock-related
   CPU cost motivates further measurement; it does not establish blocked time.
5. **Use this capture as a baseline.** Change one factor at a time, run correctness
   tests, and compare repeated measurements. Do not derive a predicted speedup
   directly from inclusive CPU percentages.

The report describes this synthetic in-memory workload only. It does not establish
file-processing throughput, performance for all vocabularies or text sizes, or
scaling on other machines. Sampling, inlining, unresolved external frames, and
run-to-run variation limit the precision of individual attributions.

## Doxygen integration

This Markdown file defines the stable Doxygen page identifier
`textanalyzer_cpu_release_x64`. Reference it from a C++ documentation comment:

```cpp
/**
 * @see @ref textanalyzer_cpu_release_x64 "Release x64 CPU profiling report"
 */
```

Or link from another Doxygen Markdown page with:

```text
@ref textanalyzer_cpu_release_x64 "Release x64 CPU profiling report"
```

Ensure the eventual Doxyfile scans this file. For a configuration run from the
TextAnalyzer project directory, the relevant settings can include:

```text
INPUT += doc/TextAnalyzer_CPU_Release_x64.md
MARKDOWN_SUPPORT = YES
FILE_PATTERNS += *.md
```

Preserve the existing source inputs and file patterns. If `doc` is already scanned
recursively with Markdown enabled, adding this explicit input is unnecessary.
The page can appear in Related Pages without replacing the documentation main page.
The `.diagsession` remains a separate Visual Studio artifact; Doxygen does not
convert it into this report or automatically bundle it with the generated HTML.
