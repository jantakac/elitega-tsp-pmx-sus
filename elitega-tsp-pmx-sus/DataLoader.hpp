#pragma once
#include "Village.hpp"
#include "DistanceMatrix.hpp"
#include <vector>
#include <tuple>
#include <filesystem>

class DataLoader {
public:
    [[nodiscard]] static std::tuple<std::vector<Village>, DistanceMatrix> load_data(
        const std::filesystem::path& ids_path,
        const std::filesystem::path& names_path,
        const std::filesystem::path& distances_path);
};