#include "maze.hpp"

#include <SFML/Graphics.hpp>
#include <SFML/System/Sleep.hpp>

namespace {

constexpr int cell_size = 17;
constexpr unsigned int window_size = maze::grid_size * cell_size;
constexpr int frame_delay_ms = 10;

bool draw_frame(sf::RenderWindow& window, const maze::Grid& grid)
{
    while (const auto event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
            return false;
        }
    }

    window.clear(sf::Color(40, 40, 40));
    sf::RectangleShape tile({cell_size - 1.0f, cell_size - 1.0f});
    for (int row = 0; row < maze::grid_size; ++row) {
        for (int column = 0; column < maze::grid_size; ++column) {
            tile.setPosition({
                static_cast<float>(column * cell_size),
                static_cast<float>(row * cell_size),
            });
            tile.setFillColor(grid[row][column] == maze::passage ? sf::Color::White : sf::Color::Black);
            window.draw(tile);
        }
    }
    window.display();
    sf::sleep(sf::milliseconds(frame_delay_ms));
    return true;
}

} // namespace

int main()
{
    sf::RenderWindow window(sf::VideoMode({window_size, window_size}), "Maze Generator");
    const auto show_frame = [&window](const maze::Grid& grid) { return draw_frame(window, grid); };
    std::mt19937 random(std::random_device{}());
    const auto grid = maze::generate(random, show_frame);

    while (window.isOpen()) {
        const auto event = window.waitEvent();
        if (!event || event->is<sf::Event::Closed>()) {
            window.close();
        } else if (event->is<sf::Event::Resized>()) {
            draw_frame(window, grid);
        }
    }
}
