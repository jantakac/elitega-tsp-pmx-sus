#include "DistanceMatrix.hpp"
#include <stdexcept>
#include <format>

DistanceMatrix::DistanceMatrix(const size_t num_villages, std::vector<uint32_t> distances)
    : num_villages_{ num_villages }, distances_{ std::move(distances) } {
    if (distances_.size() != num_villages_ * num_villages_) {
        throw std::invalid_argument("Distance matrix size mismatch.");
    }
}

uint32_t DistanceMatrix::get_distance(size_t from, size_t to) const {
    if (from >= num_villages_ || to >= num_villages_) {
        throw std::out_of_range(
            std::format("Index out of bounds: {} -> {} (size: {})", from, to, num_villages_));
    }
    return distances_[from * num_villages_ + to];
}

size_t DistanceMatrix::size() const noexcept {
    return num_villages_;
}