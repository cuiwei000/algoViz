#include "GeneticAlgorithm.h"
#include <limits>

namespace searching {

SearchResult GeneticAlgorithm::search(const SearchProblem& problem) {
    SearchResult result;
    result.nodesExpanded = 0;
    if (populationSize <= 0) populationSize = 1;
    if (maxGenerations <= 0) maxGenerations = 1;

    std::vector<std::shared_ptr<State>> population;
    population.reserve(populationSize);

    for (int i = 0; i < populationSize; ++i) {
        auto state = problem.getRandomState();
        if (!state) state = problem.getInitialState();
        if (state) population.push_back(state);
    }

    if (population.empty()) {
        result.success = false;
        return result;
    }

    std::uniform_real_distribution<double> probDist(0.0, 1.0);

    for (int gen = 0; gen < maxGenerations; ++gen) {
        double bestScore = std::numeric_limits<double>::infinity();
        size_t bestIndex = 0;

        for (size_t i = 0; i < population.size(); ++i) {
            double score = problem.heuristic(*population[i]);
            if (score < bestScore) {
                bestScore = score;
                bestIndex = i;
            }
        }

        auto bestState = population[bestIndex];
        result.visitedStates.push_back(bestState);
        result.nodesExpanded += static_cast<int>(population.size());

        if (problem.isGoal(*bestState)) {
            result.success = true;
            result.totalCost = bestScore;
            return result;
        }

        std::vector<std::shared_ptr<State>> newPopulation;
        newPopulation.reserve(populationSize);
        newPopulation.push_back(bestState);

        auto actions = problem.getActions(*bestState);
        for (int i = 1; i < populationSize; ++i) {
            std::shared_ptr<State> nextState;
            if (!actions.empty() && probDist(rng) >= mutationRate) {
                std::uniform_int_distribution<size_t> actionDist(0, actions.size() - 1);
                const auto& action = actions[actionDist(rng)];
                nextState = problem.getResult(*bestState, action);
            }
            if (!nextState) {
                nextState = problem.getRandomState();
            }
            if (!nextState) {
                nextState = bestState;
            }
            newPopulation.push_back(nextState);
        }

        population = std::move(newPopulation);
    }

    double bestScore = std::numeric_limits<double>::infinity();
    for (const auto& state : population) {
        double score = problem.heuristic(*state);
        if (score < bestScore) bestScore = score;
    }
    result.totalCost = bestScore;
    result.success = false;
    return result;
}

} // namespace searching
