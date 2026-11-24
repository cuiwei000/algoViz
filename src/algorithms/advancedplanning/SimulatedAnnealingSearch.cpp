#include "SimulatedAnnealingSearch.h"
#include <limits>
#include <algorithm>
#include <iostream>
#include <cmath>

namespace searching {

SearchResult SimulatedAnnealingSearch::search(const SearchProblem& problem) {
    SearchResult result;
    result.nodesExpanded = 0;
    
    auto current = problem.getInitialState();
    if (!current) {
        result.success = false;
        return result;
    }
    result.visitedStates.push_back(current);

    double currentVal = problem.heuristic(*current);
    std::vector<Action> path; // Track path just in case, though it can be long

    std::uniform_real_distribution<double> dist(0.0, 1.0);

    // Limit iterations to prevent infinite loops if schedule doesn't cool fast enough
    const int MAX_ITERATIONS = 100000;

    for (int t = 1; t <= MAX_ITERATIONS; ++t) {
        double T = schedule(t);
        
        // Check goal
        if (problem.isGoal(*current)) {
            result.success = true;
            result.totalCost = currentVal;
            result.solution = path; // Return path to goal
            return result;
        }
        
        if (T < 1e-10) { // Frozen
            result.success = false;
            result.totalCost = currentVal;
            return result;
        }

        auto actions = problem.getActions(*current);
        if (actions.empty()) {
            result.success = false;
            result.totalCost = currentVal;
            return result;
        }

        // Pick a random successor
        std::uniform_int_distribution<size_t> actionDist(0, actions.size() - 1);
        size_t idx = actionDist(rng);
        const auto& action = actions[idx];
        
        auto next = problem.getResult(*current, action);
        if (!next) continue;
        
        result.nodesExpanded++;
        double nextVal = problem.heuristic(*next);
        double deltaE = nextVal - currentVal; // Minimize cost: delta < 0 is improvement

        bool accept = false;
        if (deltaE < 0) {
            accept = true;
        } else {
            // Worsening: accept with probability exp(-deltaE / T)
            // deltaE is positive
            double probability = std::exp(-deltaE / T);
            if (dist(rng) < probability) {
                accept = true;
            }
        }

        if (accept) {
            current = next;
            currentVal = nextVal;
            path.push_back(action);
            result.visitedStates.push_back(current);
        }
    }
    
    // Max iterations reached
    result.success = false;
    result.totalCost = currentVal;
    return result;
}

} // namespace searching
