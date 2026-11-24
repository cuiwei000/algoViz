#pragma once
#include "algorithms/SearchAlgorithm.h"

namespace searching {

class IterativeDeepeningDFS : public SearchAlgorithm {
public:
    SearchResult search(const SearchProblem& problem) override;
};

} // namespace searching
