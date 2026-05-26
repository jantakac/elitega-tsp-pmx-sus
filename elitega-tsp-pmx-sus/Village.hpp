#pragma once
#include <string>
#include <cstdint>

struct Village {
    std::string name{};
    size_t matrix_index{ 0 };
    uint32_t id{ 0 };
};