# TextAnalyzer

TextAnalyzer is a C++ console application developed with **Visual Studio Community** as the Module 5 capstone project. It analyzes text files and produces a report covering word frequency, readability, and dictionary-based sentiment. Analysis tasks run concurrently through a thread pool.

## Documentation

The project's documentation is collected in **[TextAnalyzer/doc/](TextAnalyzer/doc/)**, located locally at:

```text
C:\Dev\curso2526\AdvancedCpp\Mod5Capstone\TextAnalyzer\doc\
```

| Resource | Description |
| --- | --- |
| [Generated Doxygen documentation](TextAnalyzer/doc/html/index.html) | HTML documentation for the source code, classes, and relationships. Open `index.html` in a web browser to browse it locally. |
| [Execution flow diagram](TextAnalyzer/doc/TextAnalysisSystem_flow.md) | Explains the analysis workflow, task submission, futures, exception handling, and object lifetimes. View the diagrams with a Markdown viewer that supports Mermaid. |
| [CPU profiling report](TextAnalyzer/doc/TextAnalyzer_CPU_Release_x64.md) | Describes the Release x64 profiling workload, measured results, performance hotspots, and conclusions. |
| [Visual Studio profiler capture](TextAnalyzer/doc/TextAnalyzer_CPU_Release_x64.diagsession) | Original CPU profiling session; open it in Visual Studio to inspect the recorded data. |

## Build and run

1. Open [Mod5Capstone.sln](Mod5Capstone.sln) in Visual Studio Community with the **Desktop development with C++** workload installed.
2. Select the `TextAnalyzer` project and the desired build configuration, then build the solution. Use **Release | x64** for performance measurements.
3. Run the executable from a terminal, providing a text file and an optional thread count:

   ```text
   TextAnalyzer.exe <filename> [num_threads]
   ```

Normal execution requires all test switches in [RunConfig.h](TextAnalyzer/RunConfig.h) to be set to `0`. If a test suite is enabled, the application runs the selected tests instead. See the [test guide](TextAnalyzer/tests/README.md) for details.

## Project layout

```text
Mod5Capstone/
|-- Mod5Capstone.sln       Visual Studio solution
|-- README.md             Project overview
|-- GuideDoxy.md           Doxygen setup guide
`-- TextAnalyzer/
    |-- TextAnalyzer.vcxproj
    |-- *.h / *.cpp        Application source code
    |-- tests/            Test suites and profiling workload
    |-- Doxyfile          Doxygen configuration
    `-- doc/              Flow diagram, profiling report, and generated HTML
```

For further technical details, see the [project README](TextAnalyzer/README.md). To regenerate the HTML documentation, install Doxygen and Graphviz, then run `doxygen Doxyfile` from the `TextAnalyzer` directory. The output is written to `TextAnalyzer/doc/html/`.
