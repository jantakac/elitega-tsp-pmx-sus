#pragma once
#include "IMutationStrategy.hpp"

class SwapMutation final : public IMutationStrategy {
public:
    void mutate(Chromosome& chromosome, double mutation_rate, std::mt19937& rng) override;
};