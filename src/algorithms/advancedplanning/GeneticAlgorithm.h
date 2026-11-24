#pragma once
#include "algorithms/SearchAlgorithm.h"
#include <random>

namespace searching {

/**
 * @brief Genetic Algorithm
 * 
 * Population-based search with selection, crossover, and mutation.
 */
class GeneticAlgorithm : public SearchAlgorithm {
public:
    GeneticAlgorithm(int popSize = 100, double mutationRate = 0.1, int maxGens = 1000)
        : populationSize(popSize), mutationRate(mutationRate), maxGenerations(maxGens) {}

    SearchResult search(const SearchProblem& problem) override;

private:
    int populationSize;
    double mutationRate;
    int maxGenerations;
    std::mt19937 rng{std::random_device{}()};
};

} // namespace searching
