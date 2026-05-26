#pragma once
#include "Population.hpp"
#include <vector>
#include <random>

class ISelectionStrategy {
public:
    virtual ~ISelectionStrategy() = default;

    [[nodiscard]] virtual std::vector<Chromosome> select(
        const Population& population,
        size_t num_to_select,
        std::mt19937& rng) = 0;
};