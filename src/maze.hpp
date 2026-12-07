#pragma once

#include <array>
#include <functional>
#include <random>

namespace maze {

inline constexpr int grid_size = 55;
inline constexpr char wall = '#';
inline constexpr char passage = '.';

using Grid = std::array<std::array<char, grid_size>, grid_size>;
using FrameCallback = std::function<bool(const Grid&)>;

// Returning false from on_frame stops generation and returns the partial grid.
Grid generate(std::mt19937& random, const FrameCallback& on_frame = {});

} // namespace maze
