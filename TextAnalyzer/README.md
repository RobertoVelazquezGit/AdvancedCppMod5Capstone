# TextAnalyzer

TextAnalyzer is a C++ application that analyzes word frequency, readability, and
sentiment. TextAnalysisSystem owns the three analyzers and submits their work to
ThreadPool, collecting typed results in `std::any` and generating an English report.

## Architecture

- TextAnalysisSystem coordinates text/file analysis and batch reports.
- TextAnalyzer defines the abstract analyzer interface.
- WordFrequencyAnalyzer counts normalized words.
- ReadabilityAnalyzer calculates seven readability metrics.
- SentimentAnalyzer calculates dictionary-based sentiment.
- AnalyzerFactory constructs analyzers; AnalysisEngine can own and delegate to one analyzer.
- ThreadPool executes queued tasks and returns futures.
- FileHandling provides file reading, writing, and directory listing.

See [the execution flow](doc/TextAnalysisSystem_flow.md) for task submission,
futures, exception handling, and object lifetimes. Its Mermaid diagrams are
intended for a Mermaid-capable Markdown viewer; the accompanying prose remains
available in Doxygen. Doxygen's structural diagrams use Graphviz.

## Running the application and tests

Build the Visual Studio project using its selected configuration. With all test
switches in `RunConfig.h` set to zero, the command line is:

```text
TextAnalyzer.exe <filename> [num_threads]
```

The program analyzes the file and prints a report. Optional suites are selected
at compile time through `RunConfig.h`; rebuild after changing a switch. When any
suite is enabled, main executes selected suites instead of normal startup.
See [the test guide](tests/README.md).

## CPU profiling report

@ref textanalyzer_cpu_release_x64 "Release x64 CPU profiling report" documents
our Visual Studio CPU Usage baseline, the measured workload, interpretation of
Total/Self CPU, stream and locale hotspots, limitations, and proposed experiments.

The report uses the stable Doxygen page identifier `textanalyzer_cpu_release_x64`.
It is included as a related page and can also be referenced in source comments:

```cpp
/// @see @ref textanalyzer_cpu_release_x64
```

The original `doc/TextAnalyzer_CPU_Release_x64.diagsession` is a separate Visual
Studio capture. Open it in Visual Studio; Doxygen does not convert or embed it.
The profiling workload is selected with `PROFILER_RUN_TESTS`. Use Release x64
for performance measurements and keep matching executable/PDB files.

## Regenerating this documentation

Requires Doxygen and Graphviz (`dot`) on PATH. From the project directory:

```powershell
doxygen Doxyfile
```

Open `doc/html/index.html`. Generation follows the parent directory's
`GuideDoxy.md`: HTML, private members, source browsing, class/collaboration,
include, call, and caller diagrams. LaTeX output is disabled. Static call diagrams
are source relationships, not measured CPU call graphs.

The Doxyfile enables all test switches only for documentation preprocessing,
so optional test implementations are included without editing RunConfig.h.
Generated output and build directories are excluded from the input scan.
Generation diagnostics are written to `doc/doxygen-warnings.log`.
