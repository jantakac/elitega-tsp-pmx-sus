#pragma once
#include "Chromosome.hpp"
#include <random>

class IMutationStrategy {
public:
    virtual ~IMutationStrategy() = default;

    virtual void mutate(Chromosome& chromosome, double mutation_rate, std::mt19937& rng) = 0;
};