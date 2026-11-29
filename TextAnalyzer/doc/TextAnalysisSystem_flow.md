# TextAnalysisSystem Flow

The diagrams use Mermaid and can be displayed in a Markdown viewer with Mermaid support. This document describes the project's current implementation.

## 1. What `main` currently executes

If test suites are enabled through `RunConfig.h`, `main` runs all selected suites and exits with status 0 if they pass, or 1 otherwise. Normal application startup is skipped in that case. This also applies to the profiling workload selected by `PROFILER_RUN_TESTS`: `main` calls `Tests::runProfilerTests()` after any other selected suites. Changing these compile-time switches requires rebuilding.

Otherwise, `main` expects `<filename> [num_threads]`. It constructs `TextAnalysisSystem`, calls `analyzeFile(filename)` (which delegates to `analyzeText`), and prints `generateReport(results)` to standard output. It does not call `batchProcess` or save a report file in this path.

```mermaid
flowchart TD
    A[main] --> B{Any test or profiling suite enabled?}
    B -->|Yes| C[Run selected suites including profiling and return combined status]
    B -->|No| D{Filename supplied?}
    D -->|No| E[Print usage and return 1]
    D -->|Yes| F[Read filename and optional numThreads]
    F --> G[Construct pool and three analyzers]
    G --> H[analyzeFile: read file and call analyzeText]
    H --> I{Is the results map empty?}
    I -->|Yes| J[Return 1: analysis error already reported]
    I -->|No| K[generateReport and print to standard output]
    K --> L[Destroy system and return 0]
```

Standard exceptions escaping argument conversion, construction, or report generation are caught by `main`, printed to standard error, and produce exit status 1. `analyzeFile` catches standard reading or analysis exceptions itself and returns an empty map. An empty input file is still analyzed normally and does not by itself produce an empty results map.

The worker count defaults to `std::thread::hardware_concurrency()`. A count of zero is rejected by `ThreadPool`, including when that default returns zero.

The constructor stores the analyzers in a `vector<unique_ptr<TextAnalyzer>>`, which owns those objects. The factory creates a word frequency analyzer, a readability analyzer, and a sentiment analyzer.

## 2. Batch processing flow

```mermaid
flowchart TD
    A[Caller invokes batchProcess] --> B[listFiles: select files by extension]
    B --> C[Create output directory and check that it differs from input]
    C --> D{Any files left?}
    D -->|Yes| E[analyzeFile: read contents]
    E --> F[analyzeText: run analyzers and collect results]
    F --> G{Is the results map empty?}
    G -->|Yes| D
    G -->|No| H[generateReport: build report text]
    H --> I[writeTextFile: save name_report.txt]
    I --> D
    D -->|No| J[Return to caller]
```

Files are processed **one at a time**. Within each file, the analyzers can run in parallel, depending on the available workers.

Batch setup errors propagate to the caller. `analyzeFile` catches standard exceptions, reports the error, and returns an empty map; `batchProcess` skips that file. If generating or writing a report throws a standard exception, the error is reported and processing continues with the next file.

## 3. The two loops in `analyzeText`

`analyzeText` submits one task per analyzer to the pool, then collects their results through futures.

### First loop: submit tasks

Simplified implementation code:

```cpp
for (const auto& analyzer : analyzers) {
    futures.push_back(threadPool.enqueue([analyzer = analyzer.get(), &text] {
        return std::make_pair(analyzer->getName(), analyzer->analyze(text));
    }));
}
```

Each iteration performs these steps:

1. Construct a lambda that captures a pointer to the analyzer and a reference to the text.
2. `enqueue` prepares the task and places it in the pool's queue.
3. `enqueue` returns a `future` associated with that task.
4. The `future` is moved into the `futures` vector.

The pointer does not transfer ownership of the analyzer. The text is not copied for each task either. Workers may start executing tasks while the calling thread is still submitting the remaining ones.

### Second loop: collect results

```cpp
for (auto& future : futures) {
    auto result = future.get();
    results.emplace(std::move(result.first), std::move(result.second));
}
```

`get()` waits if the task has not finished yet. If it has already finished, `get()` retrieves its result without executing it again. If the task threw an exception, `get()` rethrows it in the calling thread.

The task returns a `pair<string, any>` containing the analyzer's name and result. The second loop moves both members into the `results` map.

**The vector stores futures, rather than the final results directly.** Each future provides access to the shared state where its task publishes a result or an exception. The map is the result container returned by `analyzeText`.

```mermaid
flowchart LR
    A[analyzers: three objects] --> B[First loop: enqueue each analyzer]
    B --> C[ThreadPool task queue]
    B --> D[Vector of three futures]
    C --> E[Workers execute the lambdas]
    E --> F[Shared states: result or exception]
    D --> G[Second loop: future.get]
    F --> G
    G --> H[results map: name and std::any]
    H --> I[Return from analyzeText]
```

All tasks are submitted before the second loop begins. Calling `enqueue(...).get()` in each iteration of the first loop would wait for each analyzer before submitting the next one, preventing their execution from overlapping.

## 4. Sequence diagram: tasks, workers, and futures

This diagram represents one task; submission is repeated for each analyzer. The pool does not permanently assign a worker to an analyzer.

```mermaid
sequenceDiagram
    participant C as Calling thread: analyzeText
    participant P as ThreadPool
    participant W as Available worker
    participant A as Concrete analyzer
    participant S as Shared state
    C->>P: enqueue(lambda)
    P->>P: Create packaged_task and obtain future
    P->>P: Enqueue wrapper and notify a worker
    P-->>C: Future associated with the task
    C->>C: Store future in the vector
    Note over C,P: Repeat submission for all three analyzers
    W->>P: Remove task while holding the mutex
    W->>W: Release mutex and execute task
    W->>A: analyze(text), inside the lambda
    A-->>W: Concrete result stored in std::any
    W->>S: packaged_task publishes the name/result pair
    Note over C,S: An exception is stored instead if the task throws
    C->>S: future.get() in the second loop
    S-->>C: Name/result pair, or rethrown exception
    C->>C: Move the pair into the results map
```

Actual execution can interleave differently: a worker may finish before the caller stores the future, or `get()` may start waiting before the task finishes. The shared state coordinates both cases.

## 5. What parallelism means here

With three available workers, all three analyzers can overlap. With only one worker, they execute one after another, but the same code still works.

Futures are visited in submission order, not completion order. If the frequency analyzer takes longer, the first `get()` may wait while readability and sentiment have already finished. Their results remain available in their respective shared states.

`batchProcess` does not submit `analyzeFile` to the same pool: that function calls `analyzeText`, which submits new tasks and waits for them. With one worker, the outer task would occupy it while waiting for inner tasks that cannot run. This is why the caller coordinates the files and the pool executes the analyzers.

## 6. Types flowing through the system

| Object | Type or contents | Purpose |
|---|---|---|
| `analyzers` | `vector<unique_ptr<TextAnalyzer>>` | Own the three analyzers |
| Submitted task | Lambda returning `pair<string, any>` | Run an analyzer and associate its name |
| `futures` | `vector<future<pair<string, any>>>` | Wait for and retrieve each result |
| `results` | `map<string, any>` | Collect results by name |
| Frequency result | `unordered_map<string, int>` inside `any` | Count words |
| Readability result | `ReadabilityAnalyzer::ReadabilityMetrics` inside `any` | Store the seven metrics |
| Sentiment result | `double` inside `any` | Store the score |
| Report | `string` | Present results as text |

`std::any` allows different payload types to be stored through a single container value type. `generateReport` uses `std::any_cast` with the expected type for each analyzer name.

## 7. Data lifetime and exceptions

Tasks borrow the text and the analyzers. Therefore, `analyzeText` waits for accepted tasks before leaving, even if an exception occurs during submission or result collection. Its `catch` block calls `wait()` on futures that are still valid, then rethrows the original exception.

`wait()` only waits; `get()` retrieves the result or rethrows its exception. After `get()` is called, that future is no longer valid, even if `get()` threw an exception. This explains the `future.valid()` check in the cleanup block.

The caller must keep the system alive and must not modify the text during analysis. When `analyzeText` returns or propagates an exception, its accepted tasks are no longer using those borrowed objects.


## 8. Report formatting

`generateReport` formats existing results; it does not run analyzers or perform file I/O. `main` prints its returned string, while `batchProcess` writes it to a separate report file.

- The English report starts with `Text Analysis Report`.
- Sections follow the analyzer-name order of the results map, not task completion order.
- Word frequencies are copied into an ordered map and listed alphabetically. An empty frequency map prints `No words found.`.
- Readability includes all seven metrics. Average sentence length is measured in words; average word length is measured in syllables.
- Sentiment is printed as a score in the range [-1, 1].
- Floating-point values use two decimal places and the classic locale's decimal point.
- An empty results map prints `No analysis results available.`. Missing analyzers are omitted; unknown names receive an unsupported-format message.
- A recognized analyzer name with the wrong `std::any` payload type causes `std::bad_any_cast`.

Batch processing scans one directory level with an exact, case-sensitive extension filter. It snapshots the input list before preparing the output directory. Each output name uses the input stem plus `_report.txt`; existing reports are overwritten. Non-standard exceptions propagate rather than being logged and skipped.


## 9. Profiling workload flow

`tests/ProfilerTests.cpp` exercises the same `analyzeText` and `generateReport`
methods described above. It does not use `analyzeFile` or `batchProcess`.
At this review, `PROFILER_RUN_TESTS` is set to `0` in `RunConfig.h`. To run only
the profiling workload, set it to `1`, leave the other suites at `0`, and rebuild.
No command-line arguments or input files are required for this path.

The configured workload parameters are 100000 generated lines (1500000 words),
20 measured iterations, and 3 worker threads. These are controlled by
`PROFILER_TEXT_LINES`, `PROFILER_ITERATIONS`, and `PROFILER_THREADS`.

```mermaid
flowchart TD
    A[main calls runProfilerTests] --> B[Generate text once in memory]
    B --> C[Construct one TextAnalysisSystem]
    C --> D[Warm-up: analyze text, validate results, generate report]
    D --> E[Start steady-clock timer]
    E --> F{More measured iterations?}
    F -->|Yes| G[analyzeText using the same system and text]
    G --> H[Validate results and generate report]
    H --> I[Accumulate report bytes and release iteration results]
    I --> F
    F -->|No| J[Stop timer and print elapsed time and report bytes]
    J --> K[Destroy system and return success to main]
```

The workload catches standard and non-standard exceptions, logs a failure, and
returns `1`; successful completion returns `0`. `main` combines that status with
those of any other enabled suites.

Each analysis waits for its accepted tasks before the next iteration begins.
Parallelism remains between the three analyzers, not between iterations.
Reports are generated in memory and are not printed in full or written to files.
The `std::uint64_t` byte counter accumulates report sizes, not the reports themselves.

The printed duration includes analysis, validation, report formatting, and
release of per-iteration results. It excludes input generation, system
construction, warm-up, and system destruction. A profiler capturing the full
process also records those excluded phases; console messages do not automatically
restrict the profiler capture interval.

Use Release x64 for performance measurements. See the
[CPU profiling report](TextAnalyzer_CPU_Release_x64.md) for the recorded baseline,
percentage interpretation, conclusions, and limitations. Its Doxygen page can
also be referenced as @ref textanalyzer_cpu_release_x64.
