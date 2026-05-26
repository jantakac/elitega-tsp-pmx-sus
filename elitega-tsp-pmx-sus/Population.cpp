#include "Population.hpp"
#include <algorithm>
#include <stdexcept>

Population::Population(const size_t reserve_capacity) {
    individuals_.reserve(reserve_capacity);
}

Population::Population(std::vector<Chromosome> individuals)
    : individuals_{ std::move(individuals) } {
}

void Population::sort() noexcept {
    std::ranges::sort(individuals_);
}

size_t Population::size() const noexcept {
    return individuals_.size();
}

const Chromosome& Population::get_best() const {
    if (individuals_.empty()) {
        throw std::runtime_error("Cannot get best chromosome of an empty population.");
    }
    return individuals_.front();
}

Chromosome& Population::operator[](const size_t index) {
    return individuals_[index];
}

const Chromosome& Population::operator[](const size_t index) const {
    return individuals_[index];
}

std::vector<Chromosome>& Population::get_individuals() noexcept {
    return individuals_;
}

const std::vector<Chromosome>& Population::get_individuals() const noexcept {
    return individuals_;
}

void Population::push_back(Chromosome chromosome) {
    individuals_.push_back(std::move(chromosome));
}

void Population::clear() noexcept {
    individuals_.clear();
}