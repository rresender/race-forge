#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "scenarios/phantom_race.hpp"
#include "scenarios/silent_deadlock.hpp"
#include "scenarios/scenario.hpp"

struct Config {
    std::string scenario;
    int threads = 4;
    bool debug = false;
};

static void print_usage(const std::vector<std::unique_ptr<Scenario>>& scenarios) {
    std::cout << "Usage: raceforge --scenario=<name> [--threads=N] [--debug=true]\n\n"
              << "Scenarios:\n";
    for (const auto& s : scenarios)
        std::cout << "  " << s->name() << "\n      " << s->description() << "\n";
}

static Config parse_args(int argc, char* argv[]) {
    Config cfg;
    for (int i = 1; i < argc; ++i) {
        std::string_view arg{argv[i]};
        if (arg.starts_with("--scenario="))
            cfg.scenario = std::string{arg.substr(11)};
        else if (arg.starts_with("--threads="))
            cfg.threads = std::stoi(std::string{arg.substr(10)});
        else if (arg == "--debug=true")
            cfg.debug = true;
    }
    return cfg;
}

int main(int argc, char* argv[]) {
    std::vector<std::unique_ptr<Scenario>> scenarios;
    scenarios.push_back(std::make_unique<PhantomRace>());
    scenarios.push_back(std::make_unique<SilentDeadlock>());

    if (argc < 2) {
        print_usage(scenarios);
        return 1;
    }

    auto cfg = parse_args(argc, argv);

    for (const auto& s : scenarios) {
        if (s->name() == cfg.scenario) {
            auto result = s->run({cfg.threads, cfg.debug});
            std::cout << (result.passed ? "[PASS] " : "[FAIL] ") << result.message << "\n";
            return result.passed ? 0 : 1;
        }
    }

    std::cerr << "Unknown scenario: '" << cfg.scenario << "'\n\n";
    print_usage(scenarios);
    return 1;
}
