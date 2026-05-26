#pragma once
#include <vector>
#include <cstdint>
#include <cstddef>

class DistanceMatrix {
public:
    DistanceMatrix() = default;
    explicit DistanceMatrix(size_t num_villages, std::vector<uint32_t> distances);

    [[nodiscard]] uint32_t get_distance(size_t from, size_t to) const;
    [[nodiscard]] size_t size() const noexcept;

private:
    size_t num_villages_{ 0 };
    std::vector<uint32_t> distances_{};
};