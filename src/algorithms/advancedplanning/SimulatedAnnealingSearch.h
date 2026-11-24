#pragma once
#include "algorithms/SearchAlgorithm.h"
#include <functional>
#include <random>
#include <cmath>

namespace searching {

/**
 * @brief Simulated Annealing Search
 * 
 * Probabilistically accepts worse moves to escape local optima.
 * Uses a cooling schedule.
 */
class SimulatedAnnealingSearch : public SearchAlgorithm {
public:
    using Schedule = std::function<double(int)>;

    // Default schedule: T = 100 * 0.99^t
    SimulatedAnnealingSearch(Schedule sched = nullptr) {
        if (sched) {
            schedule = sched;
        } else {
            schedule = [](int t) {
                return 100.0 * std::pow(0.99, t);
            };
        }
    }

    SearchResult search(const SearchProblem& problem) override;

private:
    Schedule schedule;
    std::mt19937 rng{std::random_device{}()};
};

} // namespace searching
