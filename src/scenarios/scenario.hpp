#pragma once
#include <string>

struct ScenarioConfig {
    int threads;
    bool debug;
};

struct ScenarioResult {
    bool passed;
    std::string message;
};

class Scenario {
public:
    virtual ~Scenario() = default;
    virtual ScenarioResult run(const ScenarioConfig& cfg) = 0;
    virtual std::string name() const = 0;
    virtual std::string description() const = 0;
};
