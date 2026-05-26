#pragma once
#include "Chromosome.hpp"
#include <utility>
#include <random>

class ICrossoverStrategy {
public:
    virtual ~ICrossoverStrategy() = default;

    [[nodiscard]] virtual std::pair<Chromosome, Chromosome> crossover(
        const Chromosome& parent1,
        const Chromosome& parent2,
        std::mt19937& rng) = 0;
};