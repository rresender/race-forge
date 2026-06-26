#include "../src/scenarios/phantom_race.hpp"

#include <atomic>
#include <format>
#include <iostream>
#include <thread>
#include <vector>

static constexpr int INCREMENTS_PER_THREAD = 100'000;

// FIX: std::atomic<int> + fetch_add(1) make the increment indivisible.
// fetch_add is a single CPU instruction (LOCK XADD on x86, LDADD on ARM).
// No two threads can interleave their LOAD/ADD/STORE — lost updates impossible.
static std::atomic<int> shared_counter = 0;

static void worker(int id, bool debug) {
    for (int i = 0; i < INCREMENTS_PER_THREAD; ++i)
        shared_counter.fetch_add(1);

    if (debug)
        std::cout << std::format("  [thread {}] done\n", id);
}

ScenarioResult PhantomRace::run(const ScenarioConfig& cfg) {
    shared_counter = 0;

    const long expected = static_cast<long>(cfg.threads) * INCREMENTS_PER_THREAD;

    std::cout << std::format(
        "[phantom-race] launching {} threads × {} increments = {} expected\n",
        cfg.threads, INCREMENTS_PER_THREAD, expected);

    std::vector<std::thread> threads;
    threads.reserve(cfg.threads);

    for (int i = 0; i < cfg.threads; ++i)
        threads.emplace_back(worker, i, cfg.debug);

    for (auto& t : threads)
        t.join();

    const long actual = shared_counter;
    const long lost   = expected - actual;

    std::cout << std::format(
        "[phantom-race] expected={} actual={} lost={} ({:.2f}% corruption)\n",
        expected, actual, lost,
        100.0 * lost / expected);

    if (actual == expected) {
        return {true, "No corruption detected"};
    }
    return {false, std::format("DATA RACE: {} updates were lost", lost)};
}
