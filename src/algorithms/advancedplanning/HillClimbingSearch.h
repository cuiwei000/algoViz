#pragma once
#include "algorithms/SearchAlgorithm.h"

namespace searching {

/**
 * @brief Hill Climbing Search (Steepest Ascent)
 * 
 * Iteratively moves to the best neighbor until no neighbor is better.
 * This version minimizes the heuristic cost (Cost Climbing?).
 */
class HillClimbingSearch : public SearchAlgorithm {
public:
    SearchResult search(const SearchProblem& problem) override;
};

} // namespace searching
