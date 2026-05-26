#pragma once
#include "ISelectionStrategy.hpp"

class SusSelection final : public ISelectionStrategy {
public:
    [[nodiscard]] std::vector<Chromosome> select(
        const Population& population,
        size_t num_to_select,
        std::mt19937& rng) override;
};