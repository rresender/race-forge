# 🧨 RaceForge

**A Concurrency Chaos Lab for Engineers Who Debug the Impossible (C++)**

> 🚧 **Status: In active development** — the architecture and first scenarios are being built now.

---

> *Most engineers can write concurrent code.*
> *Very few can explain why it breaks under pressure.*

**RaceForge** is a controlled chaos environment built in **C++** to simulate, inject, and diagnose real-world concurrency failures — the kind that only appear in production at 3AM.

---

## ⚔️ The Problem

Concurrency bugs are:

* Non-deterministic
* Extremely hard to reproduce
* Invisible in local environments
* Catastrophic at scale

Traditional learning focuses on:

* `std::thread`, `std::mutex`, `std::atomic`
* basic synchronization patterns

But ignores:

* scheduler behavior
* memory ordering
* contention under load
* undefined behavior

**Result?**

Engineers who can write concurrent code…
but cannot debug it.

---

## 🧪 The Idea

RaceForge flips the model:

👉 Instead of writing correct code
👉 You investigate **broken systems under pressure**

With the help of AI, RaceForge:

* Injects subtle race conditions
* Creates deadlocks that only appear under load
* Simulates scheduler chaos
* Removes obvious debugging signals

You are not coding.

You are **doing incident response**.

---

## 🧠 What This Trains

### Deep Technical Understanding

* Race conditions (true vs benign)
* Memory visibility & ordering (`std::memory_order`)
* Lock contention & priority inversion
* CPU-level effects (cache lines, false sharing)

### Real-World Skills

* Reading stack traces (`gdb`, `lldb`)
* Analyzing core dumps
* Profiling threads & CPU usage
* Forming and testing hypotheses
* Debugging without clear signals

---

## 🤖 AI as a Chaos Partner

RaceForge is designed for **pair programming with AI** — but not in the usual way.

You don't ask:

> "fix this bug"

You ask:

> "make this harder to debug"

### Example Prompts

```text
Inject a race condition using std::atomic with incorrect memory ordering.
It should only fail under high contention.
Avoid crashes.
```

```text
Create a deadlock involving 3 mutexes with circular dependency.
Make it intermittent.
```

```text
Introduce false sharing between threads to degrade performance subtly.
```

👉 The AI becomes your **adversary**, not your assistant.

---

## 🏗️ Architecture

```
                +----------------------+
                |   Chaos Controller   |
                +----------+-----------+
                           |
        +------------------+------------------+
        |                                     |
+---------------+                   +------------------+
| Worker Pool   |                   | Load Generator   |
| (std::thread) |                   | (stress engine)  |
+-------+-------+                   +--------+---------+
        |                                    |
        +-----------+------------+-----------+
                    |
             +------+------+
             | Shared State |
             | (mutex/atomic)|
             +-------------+
```

---

## 🔥 Scenarios

Each scenario simulates real production failures.

| Scenario            | Status      | Description                                              |
|---------------------|-------------|----------------------------------------------------------|
| Phantom Race        | 🔜 Planned  | Passes most of the time, fails only under heavy load     |
| Silent Deadlock     | 🔜 Planned  | System stops progressing — no crash, no logs             |
| Contention Collapse | 🔜 Planned  | Throughput drops while CPU appears normal                |
| False Sharing Trap  | 🔜 Planned  | Performance degrades without obvious cause               |
| Starvation Scenario | 🔜 Planned  | One thread never progresses                              |

---

## 🛠️ Prerequisites

* **OS:** macOS or Linux
* **Compiler:** Clang 14+ or GCC 12+ with C++20 support
* **Build:** CMake 3.20+
* **Debuggers:** `gdb` or `lldb`
* **Profiling:** `perf` (Linux) or `Instruments` (macOS), `valgrind`

---

## 🚀 Getting Started

> Build system and first scenario are under construction. Instructions will be updated as each piece lands.

```bash
# Clone
git clone https://github.com/YOUR_USERNAME/race-forge.git
cd race-forge

# Build (coming soon)
cmake -S . -B build
cmake --build build

# Run a scenario (coming soon)
./build/raceforge --scenario=phantom-race
./build/raceforge --scenario=phantom-race --threads=1000
./build/raceforge --scenario=deadlock --debug=true
```

---

## 🕵️ Your Mission

For each scenario:

1. Observe behavior
2. Form a hypothesis
3. Collect evidence
4. Validate or refute
5. Fix without degrading performance

---

## 💀 Rules

* No guessing
* No random fixes
* No "it works now"

Only:

> evidence → reasoning → validation

---

## 🗺️ Roadmap

- [ ] Project scaffolding (CMake, directory structure)
- [ ] Chaos Controller + Worker Pool skeleton
- [ ] Scenario: Phantom Race
- [ ] Scenario: Silent Deadlock
- [ ] Scenario: Contention Collapse
- [ ] Scenario: False Sharing Trap
- [ ] Scenario: Starvation
- [ ] AI-driven chaos injection engine
- [ ] Thread interaction visualization
- [ ] Distributed concurrency scenarios

---

## 🤝 Contributing

This project is in early development. If you want to contribute:

1. Open an issue describing the scenario or bug you want to tackle
2. Fork, branch, implement
3. Submit a PR with a clear description of the concurrency failure being modeled

All scenarios must be reproducible and include a documented investigation path.

---

## 🧬 Philosophy

> "The best engineers are not the ones who write perfect code."
> "They are the ones who understand why code fails."

---

## 🧑‍💻 Author

Built by an engineer obsessed with:

* debugging the undebuggable
* understanding systems under stress
* low-level performance & behavior
* turning chaos into knowledge

---

## ⭐ Final Thought

If you can debug RaceForge under pressure…

You can debug production.
