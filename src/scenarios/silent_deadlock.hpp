#pragma once
#include "scenario.hpp"

class SilentDeadlock : public Scenario {
public:
    ScenarioResult run(const ScenarioConfig& cfg) override;
    std::string name()        const override { return "deadlock"; }
    std::string description() const override {
        return "Circular mutex dependency — system freezes with no crash or log";
    }
};
