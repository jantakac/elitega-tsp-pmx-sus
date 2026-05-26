#pragma once
#include <vector>
#include <cstdint>

struct Chromosome {
    std::vector<size_t> genes{};
    double fitness{ 0.0 };
    uint32_t total_distance{ 0 };

    explicit Chromosome(std::vector<size_t> t_genes)
        : genes{ std::move(t_genes) } {
    }

    Chromosome() = default;

    auto operator<=>(const Chromosome& other) const noexcept {
        return total_distance <=> other.total_distance;
    }

    bool operator==(const Chromosome& other) const noexcept {
        return total_distance == other.total_distance && genes == other.genes;
    }
};