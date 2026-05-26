#pragma once
#include "Chromosome.hpp"
#include "Population.hpp"
#include "DistanceMatrix.hpp"

class FitnessEvaluator {
public:
    explicit FitnessEvaluator(const DistanceMatrix& distance_matrix);

    void evaluate(Chromosome& chromosome) const;
    void evaluate(Population& population) const;

private:
    const DistanceMatrix& distance_matrix_;
};