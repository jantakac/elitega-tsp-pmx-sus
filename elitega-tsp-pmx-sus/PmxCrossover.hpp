#pragma once
#include "ICrossoverStrategy.hpp"

class PmxCrossover final : public ICrossoverStrategy {
public:
    [[nodiscard]] std::pair<Chromosome, Chromosome> crossover(
        const Chromosome& parent1,
        const Chromosome& parent2,
        std::mt19937& rng) override;
};