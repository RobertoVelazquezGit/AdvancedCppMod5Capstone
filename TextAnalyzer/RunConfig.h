#pragma once

/** @brief Set to 1 to enable the FileHandling test suite, or 0 to disable it. */
#ifndef FILE_HANDLING_RUN_TESTS
#define FILE_HANDLING_RUN_TESTS 0
#endif

#if FILE_HANDLING_RUN_TESTS != 0 && FILE_HANDLING_RUN_TESTS != 1
#error FILE_HANDLING_RUN_TESTS must be 0 or 1
#endif

/** @brief Set to 1 to enable WordFrequencyAnalyzer tests, or 0 to disable them. */
#ifndef WORDFREQUENCYANALYZER_RUN_TESTS
#define WORDFREQUENCYANALYZER_RUN_TESTS 0
#endif

#if WORDFREQUENCYANALYZER_RUN_TESTS != 0 && WORDFREQUENCYANALYZER_RUN_TESTS != 1
#error WORDFREQUENCYANALYZER_RUN_TESTS must be 0 or 1
#endif

/** @brief Set to 1 to enable ReadabilityAnalyzer tests, or 0 to disable them. */
#ifndef READABILITYANALYZER_RUN_TESTS
#define READABILITYANALYZER_RUN_TESTS 0
#endif

#if READABILITYANALYZER_RUN_TESTS != 0 && READABILITYANALYZER_RUN_TESTS != 1
#error READABILITYANALYZER_RUN_TESTS must be 0 or 1
#endif

/** @brief Set to 1 to enable SentimentAnalyzer tests, or 0 to disable them. */
#ifndef SENTIMENTANALYZER_RUN_TESTS
#define SENTIMENTANALYZER_RUN_TESTS 0
#endif

#if SENTIMENTANALYZER_RUN_TESTS != 0 && SENTIMENTANALYZER_RUN_TESTS != 1
#error SENTIMENTANALYZER_RUN_TESTS must be 0 or 1
#endif

/** @brief Set to 1 to enable factory and engine tests, or 0 to disable them. */
#ifndef FACTORYANALYZER_RUN_TESTS
#define FACTORYANALYZER_RUN_TESTS 0
#endif

#if FACTORYANALYZER_RUN_TESTS != 0 && FACTORYANALYZER_RUN_TESTS != 1
#error FACTORYANALYZER_RUN_TESTS must be 0 or 1
#endif

/** @brief Set to 1 to enable ThreadPool tests, or 0 to disable them. */
#ifndef TREADPOOL_RUN_TESTS
#define TREADPOOL_RUN_TESTS 0
#endif

#if TREADPOOL_RUN_TESTS != 0 && TREADPOOL_RUN_TESTS != 1
#error TREADPOOL_RUN_TESTS must be 0 or 1
#endif
/** @brief Set to 1 to enable TextAnalysisSystem integration tests, or 0 to disable. */
#ifndef TEXTANALYSISSYSTEM_RUN_TESTS
#define TEXTANALYSISSYSTEM_RUN_TESTS 0
#endif

#if TEXTANALYSISSYSTEM_RUN_TESTS != 0 && TEXTANALYSISSYSTEM_RUN_TESTS != 1
#error TEXTANALYSISSYSTEM_RUN_TESTS must be 0 or 1
#endif

/**
 * @brief Enable the deterministic profiling workload (no input files required).
 * @details For performance measurements, select Release | x64 in Visual Studio
 * and rebuild the project. Release measures optimized code, closer to the final
 * application. Debug also runs this workload, but additional checks and disabled
 * optimizations can substantially change timings and bottlenecks.
 *
 * Set this macro to 1 and leave other test suites at 0 to profile only this
 * workload. No command-line arguments are required. Set it back to 0 to return
 * to normal application startup, provided all other test suites are also off.
 * @note Recompile after changing any profiling macro below. Keep the build
 * configuration and workload parameters identical when comparing measurements.
 */
#ifndef PROFILER_RUN_TESTS
#define PROFILER_RUN_TESTS 0
#endif
#if PROFILER_RUN_TESTS != 0 && PROFILER_RUN_TESTS != 1
#error PROFILER_RUN_TESTS must be 0 or 1
#endif

/** @brief Number of generated lines; each line contains 15 words. */
#ifndef PROFILER_TEXT_LINES
#define PROFILER_TEXT_LINES 100000
#endif
/** @brief Measured analysis/report iterations, after one warm-up iteration. */
#ifndef PROFILER_ITERATIONS
#define PROFILER_ITERATIONS 20
#endif
/** @brief Fixed worker count; use 1 or 3 for comparable runs. */
#ifndef PROFILER_THREADS
#define PROFILER_THREADS 3
#endif
#if PROFILER_RUN_TESTS
#if PROFILER_TEXT_LINES < 1 || PROFILER_TEXT_LINES > 1000000
#error PROFILER_TEXT_LINES must be between 1 and 1000000
#endif
#if PROFILER_ITERATIONS < 1 || PROFILER_ITERATIONS > 10000
#error PROFILER_ITERATIONS must be between 1 and 10000
#endif
#if PROFILER_THREADS < 1 || PROFILER_THREADS > 64
#error PROFILER_THREADS must be between 1 and 64
#endif
#endif
