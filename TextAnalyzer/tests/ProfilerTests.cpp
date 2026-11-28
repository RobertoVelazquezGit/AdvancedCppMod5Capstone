/** @file ProfilerTests.cpp
 * @brief Repeatable CPU/allocation workload using the real three analyzers.
 */
#include "../RunConfig.h"
#if PROFILER_RUN_TESTS
#include "ProfilerTests.h"
#include "../TextAnalysisSystem.h"
#include "../ReadabilityAnalyzer.h"

#include <chrono>
#include <cstdint>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>

namespace {
    /** @brief Builds ASCII input once, with varied tokens and balanced sentiment.
     * @details Every line has 15 words and 3 sentences. The numbered token cycles
     * through 4096 values to exercise map allocation and report sorting too.
     */
    std::string makeProfilerText() {
        std::string text;
        /**
         * @brief Preallocates capacity without changing the string's size.
         * @details reserve() does not impose a maximum length. If later appends
         * exceed the available capacity, std::string can allocate a larger buffer
         * automatically, provided the allocation succeeds and max_size() is not
         * exceeded. The 128 characters per line are only an estimate; a low
         * estimate may cause additional reallocations, but does not truncate text.
         */
        text.reserve(static_cast<std::size_t>(PROFILER_TEXT_LINES) * 128);
        for (int i = 0; i < PROFILER_TEXT_LINES; ++i) {
            text += "Good excellent amazing research improves understanding. ";
            text += "Bad terrible awful problems require investigation! ";
            text += "Neutral item" + std::to_string(i % 4096) + " remains?\n";
        }
        return text;
    }

    /** @brief Checks concrete results without printing a large report. */
    void validate(const std::map<std::string, std::any>& results) {
        if (results.size() != 3) {
            throw std::runtime_error("Expected three analyzer results");
        }
        const auto& counts = std::any_cast<const std::unordered_map<std::string, int>&>(
            results.at("Word Frequency Analyzer"));
        const auto& metrics = std::any_cast<const ReadabilityAnalyzer::ReadabilityMetrics&>(
            results.at("Readability Analyzer"));
        const double sentiment = std::any_cast<double>(results.at("Sentiment Analyzer"));
        if (counts.at("good") != PROFILER_TEXT_LINES ||
            counts.at("awful") != PROFILER_TEXT_LINES ||
            metrics.totalWords != PROFILER_TEXT_LINES * 15 ||
            metrics.totalSentences != PROFILER_TEXT_LINES * 3 || sentiment != 0.0) {
            throw std::runtime_error("Unexpected profiling workload results");
        }
    }
}

int Tests::runProfilerTests() {
    try {
        const std::string text = makeProfilerText();
        TextAnalysisSystem system(PROFILER_THREADS);
        std::cout << "Profiler workload: " << text.size() << " bytes, "
                  << PROFILER_TEXT_LINES * 15 << " words, " << PROFILER_THREADS
                  << " workers, " << PROFILER_ITERATIONS << " iterations\n"
                  << "Warm-up..." << std::endl;
        {
            const auto results = system.analyzeText(text);
            validate(results);
            if (system.generateReport(results).empty()) {
                throw std::runtime_error("Empty warm-up report");
            }
        }
        std::cout << "Measured workload starting..." << std::endl;
        /**
         * @brief Counts report bytes accumulated across all measured iterations.
         * @details std::uint64_t provides an unsigned, exactly 64-bit counter,
         * leaving room for larger workloads. With MSVC, int and long int are
         * both 32-bit signed types, even in x64 builds, and can hold at most
         * 2,147,483,647. The current default workload fits in int, but increasing
         * the workload could exceed that limit.
         *
         * std::string::size() returns std::size_t, which would also be a natural
         * choice. Using std::uint64_t keeps this accumulator 64-bit in both
         * Win32 and x64 builds. The cast below converts each report size to the
         * accumulator's type before addition. This provides more headroom,
         * not an unlimited counter or automatic overflow detection.
         */
        std::uint64_t reportBytes = 0;
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < PROFILER_ITERATIONS; ++i) {
            const auto results = system.analyzeText(text);
            validate(results);
            const auto report = system.generateReport(results);
            if (report.empty()) {
                throw std::runtime_error("Empty report");
            }
            reportBytes += static_cast<std::uint64_t>(report.size());
        }
        const double seconds = std::chrono::duration<double>(
            std::chrono::steady_clock::now() - start).count();
        std::cout << "Profiler workload passed. Elapsed: " << seconds
                  << " s; report bytes consumed: " << reportBytes << '\n';
        return 0;
    }
    catch (const std::exception& error) {
        std::cerr << "Profiler workload failed: " << error.what() << '\n';
    }
    catch (...) {
        std::cerr << "Profiler workload failed: unknown exception\n";
    }
    return 1;
}
#endif
