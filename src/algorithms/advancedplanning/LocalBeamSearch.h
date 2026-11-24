#pragma once
#include "algorithms/SearchAlgorithm.h"

namespace searching {

/**
 * @brief Local Beam Search
 * 
 * Keeps track of k states rather than just one.
 * Selects k best successors from all successors of all k states.
 */
class LocalBeamSearch : public SearchAlgorithm {
public:
    LocalBeamSearch(int beamSize = 5) : k(beamSize) {}
    SearchResult search(const SearchProblem& problem) override;

private:
    int k;
};

} // namespace searching
