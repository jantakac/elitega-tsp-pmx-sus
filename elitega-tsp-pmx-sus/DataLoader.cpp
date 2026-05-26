#include "DataLoader.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <format>

namespace {
    size_t parse_header_count(std::ifstream& stream) {
        std::string line;
        if (!std::getline(stream, line)) {
            throw std::runtime_error("Failed to read header line.");
        }
        std::istringstream iss{ line };
        size_t count{ 0 };
        if (!(iss >> count)) {
            throw std::runtime_error("Failed to parse count from header.");
        }
        return count;
    }
}

std::tuple<std::vector<Village>, DistanceMatrix> DataLoader::load_data(
    const std::filesystem::path& ids_path,
    const std::filesystem::path& names_path,
    const std::filesystem::path& distances_path) {

    std::ifstream ids_file{ ids_path };
    std::ifstream names_file{ names_path };
    std::ifstream distances_file{ distances_path };

    if (!ids_file || !names_file || !distances_file) {
        throw std::runtime_error("Failed to open one or more input files.");
    }

    const size_t num_ids{ parse_header_count(ids_file) };
    const size_t num_names{ parse_header_count(names_file) };

    if (const size_t num_dists{ parse_header_count(distances_file) }; num_ids != num_names || num_ids != num_dists) {
        throw std::runtime_error(
            std::format("Header counts mismatch: IDs={}, Names={}, Dists={}", num_ids, num_names, num_dists));
    }

    std::vector<Village> villages;
    villages.reserve(num_ids);

    for (size_t i{ 0 }; i < num_ids; ++i) {
        uint32_t id{ 0 };
        if (!(ids_file >> id)) {
            throw std::runtime_error(std::format("Failed parsing ID at index {}.", i));
        }

        std::string name;
        std::ws(names_file);
        if (!std::getline(names_file, name)) {
            throw std::runtime_error(std::format("Failed parsing Name at index {}.", i));
        }

        name.erase(name.find_last_not_of(" \n\r\t") + 1);

        villages.emplace_back(std::move(name), i,  id);
    }

    std::vector<uint32_t> distances;
    distances.reserve(num_ids * num_ids);

    uint32_t dist{ 0 };
    while (distances_file >> dist) {
        distances.push_back(dist);
    }

    if (distances.size() != num_ids * num_ids) {
        throw std::runtime_error(
            std::format("Distance count mismatch. Expected {}, got {}", num_ids * num_ids, distances.size()));
    }

    return { std::move(villages), DistanceMatrix{num_ids, std::move(distances)} };
}