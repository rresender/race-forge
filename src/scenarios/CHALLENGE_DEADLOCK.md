# Challenge 2: Silent Deadlock

## Briefing

Two types of workers transfer values between two shared resources (A and B).
Under low thread counts the system completes normally.
Under pressure it silently freezes — no crash, no error, no log.

A watchdog will detect the stall after 5 seconds and exit.

## Your Mission

1. Run the scenario and observe — what happens?
2. Run with `--debug=true` to see the watchdog reporting progress
3. Read the source and find the circular dependency
4. Use `lldb` to attach to a frozen process and inspect thread states
5. Fix it using a single C++17 primitive — no lock ordering required

## Commands

```bash
# Build and run
cmake --preset debug && cmake --build --preset debug
./build/debug/raceforge --scenario=deadlock --threads=2
./build/debug/raceforge --scenario=deadlock --threads=2 --debug=true

# Attach lldb to a frozen process (run in a second terminal)
lldb -p $(pgrep raceforge)
(lldb) thread list
(lldb) thread backtrace all
```

## What to Look For in lldb

Each frozen thread will be stuck in a `__psynch_mutexwait` or similar syscall.
Look at the backtrace: which mutex is each thread waiting on?
Map it out — do you see a cycle?

## Rules

- No changing lock ordering manually
- No `std::lock()` + `std::unique_lock` (there is a cleaner C++17 solution)
- Only mark it solved when the scenario completes with no stall at `--threads=100`

## Hint

The fix is one word. It replaces both `std::lock_guard` calls in each function.

## Solution

When you're done: `solutions/silent_deadlock.cpp`
