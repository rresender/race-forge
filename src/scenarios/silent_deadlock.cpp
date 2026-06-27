#include "silent_deadlock.hpp"

#include <atomic>
#include <chrono>
#include <cstdlib>
#include <format>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

static constexpr int ITERATIONS = 1'000;
static constexpr int WATCHDOG_TIMEOUT_SEC = 5;

static std::mutex resource_a_mtx;
static std::mutex resource_b_mtx;
static std::atomic<int> operations_completed = 0;

// Transfers value from resource A to B.
static void transfer_a_to_b() {
    for (int i = 0; i < ITERATIONS; ++i) {
        std::scoped_lock lock(resource_a_mtx, resource_b_mtx);
        ++operations_completed;
    }
}

// Transfers value from resource B to A.
static void transfer_b_to_a() {
    for (int i = 0; i < ITERATIONS; ++i) {
        std::scoped_lock lock(resource_b_mtx, resource_a_mtx);
        ++operations_completed;
    }
}

ScenarioResult SilentDeadlock::run(const ScenarioConfig& cfg) {
    operations_completed = 0;
    const int expected = cfg.threads * ITERATIONS;

    std::cout << std::format(
        "[deadlock] launching {} threads, {} operations expected\n",
        cfg.threads, expected);

    std::vector<std::thread> threads;
    threads.reserve(cfg.threads);

    for (int i = 0; i < cfg.threads; ++i) {
        if (i % 2 == 0)
            threads.emplace_back(transfer_a_to_b);
        else
            threads.emplace_back(transfer_b_to_a);
    }

    // Watchdog: monitors progress and declares deadlock if system stalls.
    std::atomic<bool> done = false;
    std::thread watchdog([&]() {
        int prev = -1;
        int stall_count = 0;
        while (!done) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
            int curr = operations_completed.load();
            if (cfg.debug)
                std::cout << std::format("  [watchdog] operations={}/{}\n", curr, expected);
            if (curr == prev)
                ++stall_count;
            else
                stall_count = 0;
            prev = curr;
            if (stall_count >= WATCHDOG_TIMEOUT_SEC) {
                std::cout << std::format(
                    "[deadlock] STALL DETECTED — no progress for {}s (completed {}/{})\n",
                    WATCHDOG_TIMEOUT_SEC, curr, expected);
                std::quick_exit(1);
            }
        }
    });

    for (auto& t : threads)
        t.join();

    done = true;
    watchdog.join();

    std::cout << std::format("[deadlock] completed {}/{} operations\n",
        operations_completed.load(), expected);

    return {true, "No deadlock detected"};
}
