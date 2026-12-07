#include "maze.hpp"

#include <cstddef>
#include <optional>

namespace maze {
namespace {

struct Location {
    int row;
    int column;
};

struct Neighbors {
    std::array<Location, 4> locations;
    std::size_t count = 0;
};

constexpr std::array<Location, 4> directions{{
    {2, 0}, {-2, 0}, {0, 2}, {0, -2},
}};

Neighbors find_neighbors(const Grid& grid, Location cell, char tile)
{
    Neighbors neighbors{};
    for (const auto direction : directions) {
        const Location next{cell.row + direction.row, cell.column + direction.column};
        if (next.row > 0 && next.row < grid_size - 1 &&
            next.column > 0 && next.column < grid_size - 1 &&
            grid[next.row][next.column] == tile) {
            neighbors.locations[neighbors.count++] = next;
        }
    }
    return neighbors;
}

Location choose_neighbor(const Neighbors& neighbors, std::mt19937& random)
{
    std::uniform_int_distribution<std::size_t> pick(0, neighbors.count - 1);
    return neighbors.locations[pick(random)];
}

bool carve(Grid& grid, Location cell, const FrameCallback& on_frame)
{
    grid[cell.row][cell.column] = passage;
    return !on_frame || on_frame(grid);
}

bool connect(Grid& grid, Location old_cell, Location new_cell, const FrameCallback& on_frame)
{
    const Location midpoint{
        (old_cell.row + new_cell.row) / 2,
        (old_cell.column + new_cell.column) / 2,
    };
    return carve(grid, new_cell, on_frame) && carve(grid, midpoint, on_frame);
}

struct HuntResult {
    Location cell;
    Location visited_neighbor;
};

std::optional<HuntResult> hunt(const Grid& grid, std::mt19937& random)
{
    for (int row = 1; row < grid_size - 1; row += 2) {
        for (int column = 1; column < grid_size - 1; column += 2) {
            if (grid[row][column] == passage) {
                continue;
            }
            const Location cell{row, column};
            const auto visited = find_neighbors(grid, cell, passage);
            if (visited.count != 0) {
                return HuntResult{cell, choose_neighbor(visited, random)};
            }
        }
    }
    return std::nullopt;
}

} // namespace

Grid generate(std::mt19937& random, const FrameCallback& on_frame)
{
    Grid grid;
    for (auto& row : grid) {
        row.fill(wall);
    }

    Location cell{1, 1};
    if ((on_frame && !on_frame(grid)) || !carve(grid, cell, on_frame)) {
        return grid;
    }

    for (;;) {
        const auto unvisited = find_neighbors(grid, cell, wall);
        if (unvisited.count != 0) {
            const auto next = choose_neighbor(unvisited, random);
            if (!connect(grid, cell, next, on_frame)) {
                return grid;
            }
            cell = next;
            continue;
        }

        const auto found = hunt(grid, random);
        if (!found || !connect(grid, found->visited_neighbor, found->cell, on_frame)) {
            return grid;
        }
        cell = found->cell;
    }
}

} // namespace maze
