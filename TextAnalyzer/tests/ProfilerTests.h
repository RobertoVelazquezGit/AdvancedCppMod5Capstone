/** @file ProfilerTests.h
 * @brief Declares the optional deterministic TextAnalysisSystem profiling workload.
 */
#pragma once

namespace Tests {
    /** @brief Reuses one system for a warm-up and repeated analysis/report calls.
     * @details Configured in RunConfig.h. No files or command-line arguments are
     * required. Validates results in Release too; prints only a compact summary.
     * @return Zero on success, one on invalid results or an exception.
     */
    int runProfilerTests();
}
