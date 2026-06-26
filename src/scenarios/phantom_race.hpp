#pragma once
#include "scenario.hpp"

class PhantomRace : public Scenario {
public:
    ScenarioResult run(const ScenarioConfig& cfg) override;
    std::string name()        const override { return "phantom-race"; }
    std::string description() const override {
        return "Lost updates on a shared counter — only visible under high contention";
    }
};
