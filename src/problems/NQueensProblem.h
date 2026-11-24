#pragma once

#include "algorithms/SearchAlgorithm.h"
#include <vector>
#include <random>
#include <iostream>
#include <string>
#include <cmath>

namespace searching {

struct NQueensState : public State {
    int n;
    std::vector<int> queens; // queens[col] = row

    NQueensState(int size) : n(size), queens(size, 0) {}
    NQueensState(const std::vector<int>& q) : n(q.size()), queens(q) {}

    bool operator==(const State& other) const override {
        const auto* rhs = dynamic_cast<const NQueensState*>(&other);
        return rhs && queens == rhs->queens;
    }

    size_t hash() const override {
        size_t h = 0;
        for (int row : queens) {
            h ^= std::hash<int>{}(row) + 0x9e3779b9 + (h << 6) + (h >> 2);
        }
        return h;
    }
};

class NQueensProblem : public SearchProblem {
private:
    int n;
    mutable std::mt19937 rng;

public:
    explicit NQueensProblem(int size = 8) : n(size), rng(std::random_device{}()) {}

    std::shared_ptr<State> getInitialState() const override {
        // For local search problems like N-Queens, we often start with a random configuration.
        return getRandomState();
    }
    
    std::shared_ptr<State> getRandomState() const override {
        std::vector<int> q(n);
        std::uniform_int_distribution<int> dist(0, n - 1);
        for (int i = 0; i < n; ++i) {
            q[i] = dist(rng);
        }
        return std::make_shared<NQueensState>(q);
    }

    bool isGoal(const State& state) const override {
        return heuristic(state) == 0;
    }

    std::vector<Action> getActions(const State& state) const override {
        const auto* qs = dynamic_cast<const NQueensState*>(&state);
        std::vector<Action> actions;
        if (!qs) return actions;

        // Generate moves: move any queen in any column to another row
        for (int col = 0; col < n; ++col) {
            int currentRow = qs->queens[col];
            for (int row = 0; row < n; ++row) {
                if (row == currentRow) continue;
                
                // Create action name like "MoveCol3ToRow5"
                actions.push_back({
                    "MoveCol" + std::to_string(col) + "ToRow" + std::to_string(row),
                    1.0
                });
            }
        }
        return actions;
    }

    std::shared_ptr<State> getResult(const State& state, const Action& action) const override {
        const auto* qs = dynamic_cast<const NQueensState*>(&state);
        if (!qs) return nullptr;

        // Parse action
        std::string s = action.name;
        size_t toPos = s.find("ToRow");
        if (toPos == std::string::npos) return nullptr;

        int col = std::stoi(s.substr(7, toPos - 7));
        int row = std::stoi(s.substr(toPos + 5));

        std::vector<int> newQueens = qs->queens;
        newQueens[col] = row;
        return std::make_shared<NQueensState>(newQueens);
    }

    double getStepCost(const State& state, const Action& action,
                       const State& successor) const override {
        return 1.0;
    }

    // Heuristic: number of pairs of attacking queens
    double heuristic(const State& state) const override {
        const auto* qs = dynamic_cast<const NQueensState*>(&state);
        if (!qs) return 0.0;

        int attacks = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                int r1 = qs->queens[i];
                int r2 = qs->queens[j];
                
                // Same row check
                if (r1 == r2) {
                    attacks++;
                    continue;
                }
                
                // Diagonal check
                if (std::abs(r1 - r2) == std::abs(i - j)) {
                    attacks++;
                }
            }
        }
        return static_cast<double>(attacks);
    }
};

} // namespace searching
