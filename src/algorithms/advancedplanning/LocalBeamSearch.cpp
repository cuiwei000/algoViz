#include "LocalBeamSearch.h"
#include <limits>
#include <algorithm>
#include <iostream>
#include <cmath>

namespace searching {

SearchResult LocalBeamSearch::search(const SearchProblem& problem) {
    SearchResult result;
    result.nodesExpanded = 0;
    
    // Initialize k random states
    std::vector<std::shared_ptr<State>> beam;
    // We assume getInitialState is one, but we need k.
    // If problem supports getRandomState, use it.
    // Else duplicate initial state?
    // Let's use getRandomState if available, or just fill with initial.
    // Actually, beam search works better if states are diverse.
    for(int i=0; i<k; ++i) {
        auto s = problem.getRandomState();
        if(s) beam.push_back(s);
    }
    
    if(beam.empty()) {
        result.success = false;
        return result;
    }
    for (const auto& s : beam) {
        result.visitedStates.push_back(s);
    }

    const int MAX_ITERATIONS = 1000;
    
    for(int t=0; t<MAX_ITERATIONS; ++t) {
        // Collect all successors
        std::vector<std::pair<double, std::shared_ptr<State>>> candidates;
        
        for(const auto& s : beam) {
            if(problem.isGoal(*s)) {
                result.success = true;
                result.totalCost = problem.heuristic(*s);
                return result;
            }
            
            auto actions = problem.getActions(*s);
            for(const auto& a : actions) {
                auto next = problem.getResult(*s, a);
                if(next) {
                    result.nodesExpanded++;
                    double h = problem.heuristic(*next);
                    candidates.push_back({h, next});
                }
            }
        }
        
        if(candidates.empty()) break; // Dead end
        
        // Select k best
        // Sort by heuristic (ascending for minimization)
        // If we have many candidates, partial_sort is better.
        size_t keep = std::min((size_t)k, candidates.size());
        std::partial_sort(candidates.begin(), candidates.begin() + keep, candidates.end(),
            [](const auto& a, const auto& b) {
                return a.first < b.first;
            });
            
        beam.clear();
        for(size_t i=0; i<keep; ++i) {
            beam.push_back(candidates[i].second);
            result.visitedStates.push_back(candidates[i].second);
            // Check goal again?
            if(problem.isGoal(*candidates[i].second)) {
                result.success = true;
                result.totalCost = candidates[i].first;
                return result;
            }
        }
        
        // Check for stagnation? 
        // For simplicity, just run until max iterations or goal found.
    }
    
    // Return best found in beam
    double bestVal = std::numeric_limits<double>::infinity();
    for(const auto& s : beam) {
        double v = problem.heuristic(*s);
        if(v < bestVal) bestVal = v;
    }
    
    result.success = false;
    result.totalCost = bestVal;
    return result;
}

} // namespace searching
