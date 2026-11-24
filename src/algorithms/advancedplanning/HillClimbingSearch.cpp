#include "HillClimbingSearch.h"
#include <limits>
#include <algorithm>
#include <iostream>
#include <cmath>

namespace searching {

SearchResult HillClimbingSearch::search(const SearchProblem& problem) {
    SearchResult result;
    result.nodesExpanded = 0;
    result.maxFrontierSize = 1;

    auto current = problem.getInitialState();
    if (!current) {
        result.success = false;
        return result;
    }
    result.visitedStates.push_back(current);

    double currentVal = problem.heuristic(*current);
    std::vector<Action> path;

    while (true) {
        result.nodesExpanded++;

        // Check if current is goal (global optimum)
        if (problem.isGoal(*current)) {
            result.success = true;
            result.totalCost = currentVal;
            result.solution = path;
            return result;
        }

        auto actions = problem.getActions(*current);
        if (actions.empty()) {
            // Stuck at local optimum or dead end
            result.success = false;
            result.totalCost = currentVal;
            return result;
        }

        std::shared_ptr<State> bestNeighbor = nullptr;
        Action bestAction;
        double bestNeighborVal = std::numeric_limits<double>::infinity();

        for (const auto& action : actions) {
            auto neighbor = problem.getResult(*current, action);
            if (!neighbor) continue;

            double val = problem.heuristic(*neighbor);
            if (val < bestNeighborVal) {
                bestNeighborVal = val;
                bestNeighbor = neighbor;
                bestAction = action;
            }
        }

        // If no valid neighbor found
        if (!bestNeighbor) {
            result.success = false;
            result.totalCost = currentVal;
            return result;
        }

        // Check if best neighbor improves current value (minimization)
        if (bestNeighborVal >= currentVal) {
            // Local optimum reached
            result.success = false; 
            result.totalCost = currentVal;
            result.solution = path;
            return result;
        }

        // Move to best neighbor
        current = bestNeighbor;
        currentVal = bestNeighborVal;
        path.push_back(bestAction);
        result.visitedStates.push_back(current);
    }
}

} // namespace searching
