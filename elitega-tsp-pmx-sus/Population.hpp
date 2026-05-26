#pragma once
#include "Chromosome.hpp"
#include <vector>

class Population {
public:
    Population() = default;
    explicit Population(size_t reserve_capacity);
    explicit Population(std::vector<Chromosome> individuals);

    void sort() noexcept;

    [[nodiscard]] size_t size() const noexcept;
    [[nodiscard]] const Chromosome& get_best() const;
    [[nodiscard]] Chromosome& operator[](size_t index);
    [[nodiscard]] const Chromosome& operator[](size_t index) const;

    [[nodiscard]] std::vector<Chromosome>& get_individuals() noexcept;
    [[nodiscard]] const std::vector<Chromosome>& get_individuals() const noexcept;

    void push_back(Chromosome chromosome);
    void clear() noexcept;

private:
    std::vector<Chromosome> individuals_{};
};