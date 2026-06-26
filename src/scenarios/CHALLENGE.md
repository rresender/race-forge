# Challenge 1: Phantom Race

## Briefing

A shared counter is being incremented by multiple threads in parallel.
The expected final value is `threads × 100,000`.

Under low thread counts, the system appears correct.
Under pressure, silent corruption occurs — and no exception is thrown.

## Your Mission

1. Run the scenario and observe the output
2. Form a hypothesis about what is going wrong
3. Use ThreadSanitizer to collect evidence
4. Find the exact line responsible
5. Fix it without using `std::mutex`

## Commands

```bash
# Build and run — watch what happens as you increase threads
cmake --preset debug && cmake --build --preset debug
./build/debug/raceforge --scenario=phantom-race --threads=4
./build/debug/raceforge --scenario=phantom-race --threads=500

# Build with ThreadSanitizer and run — read the report carefully
cmake --preset tsan && cmake --build --preset tsan
./build/tsan/raceforge --scenario=phantom-race --threads=8
```

## Reading the TSan Report

Look for:
- Which variable is being accessed concurrently
- Which threads are involved
- Which line in the source is flagged

## Rules

- No `std::mutex`
- No guessing — form a hypothesis first, then validate
- Only mark it solved when TSan is clean and the count is exact

## Solution

When you're done: `solutions/phantom_race.cpp`
