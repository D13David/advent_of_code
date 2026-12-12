
#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iterator>
#include <map>
#include <print>
#include <queue>
#include <ranges>
#include <string>
#include <vector>

constexpr int LEVELS = 9;
constexpr std::int64_t INF = INT64_MAX / 4;
constexpr std::array<int, 4> dr{0, 0, -1, 1}, dc{-1, 1, 0, 0}, opp{1, 0, 3, 2};

using Grid = std::vector<std::string>;
using Matrix = std::array<std::array<std::int64_t, 4>, 4>;
using Costs = std::map<char, Matrix>;

int main() {
    std::ifstream input_file{"./data/day12.txt"};
    auto lines = std::string{std::istreambuf_iterator<char>{input_file}, {}} | std::views::split('\n') | std::views::filter([](auto&& line) { return !std::ranges::empty(line); }) | std::views::transform([](auto&& line) { return std::string{line.begin(), line.end()} | std::views::take_while([](char c) { return c != '\r'; }) | std::ranges::to<std::string>(); }) | std::ranges::to<std::vector>();
    std::map<char, std::array<Grid, 2>> rooms;
    for (std::size_t i = 0; i < lines.size();) {
        auto room_name = lines[i++][6];
        Grid diagrams;
        while (i < lines.size() && !lines[i].starts_with("Room "))
            diagrams.push_back(lines[i++]);
        auto diagram_count = diagrams.size() / 2;
        rooms[room_name] = {Grid(diagrams.begin(), diagrams.begin() + diagram_count), Grid(diagrams.begin() + diagram_count, diagrams.end())};
    }
    auto doors = [](int grid_size) {
        auto midpoint = grid_size / 2;
        return std::array<std::pair<int, int>, 4>{{{midpoint, 0}, {midpoint, grid_size - 1}, {0, midpoint}, {grid_size - 1, midpoint}}};
    };
    auto empty = [] {
        Matrix matrix;
        std::ranges::for_each(matrix, [](auto& row) { row.fill(INF); });
        return matrix;
    };
    auto mundane = [&](Grid const& grid) {
        auto grid_size = static_cast<int>(grid.size());
        auto door_positions = doors(grid_size);
        auto distances = empty();

        for (int source = 0; source < 4; ++source) {
            auto [source_row, source_col] = door_positions[source];
            std::vector distance(grid_size * grid_size, INF);
            std::queue<int> queue;
            distance[source_row * grid_size + source_col] = 0;
            queue.push(source_row * grid_size + source_col);

            while (!queue.empty()) {
                auto current = queue.front(); queue.pop();
                auto [row, col] = std::pair{current / grid_size, current % grid_size};

                for (int direction = 0; direction < 4; ++direction) {
                    auto next_row = row + dr[direction], next_col = col + dc[direction], next = next_row * grid_size + next_col;
                    if (next_row < 0 || next_row >= grid_size || next_col < 0 || next_col >= grid_size || grid[next_row][next_col] != '.' || distance[next] != INF) continue;
                    distance[next] = distance[current] + 1;
                    queue.push(next);
                }
            }

            for (int target = 0; target < 4; ++target) {
                auto [target_row, target_col] = door_positions[target];
                distances[source][target] = distance[target_row * grid_size + target_col];
            }
        }
        return distances;
    };
    auto recursive = [&](Grid const& grid, Costs const& costs) {
        auto grid_size = static_cast<int>(grid.size());
        auto door_positions = doors(grid_size);
        auto encode_state = [grid_size](int row, int col, int direction) { return (row * grid_size + col) * 4 + direction; };
        auto distances = empty();

        for (int source = 0; source < 4; ++source) {
            auto [source_row, source_col] = door_positions[source];
            std::vector distance(grid_size * grid_size * 4, INF);
            using QueueEntry = std::pair<std::int64_t, int>;
            std::priority_queue<QueueEntry, std::vector<QueueEntry>, std::greater<>> queue;
            distance[encode_state(source_row, source_col, source)] = 0;
            queue.push({0, encode_state(source_row, source_col, source)});

            while (!queue.empty()) {
                auto [current_cost, current_state] = queue.top(); queue.pop();
                if (current_cost != distance[current_state]) continue;

                auto direction = current_state % 4, cell = current_state / 4, row = cell / grid_size, col = cell % grid_size;
                auto relax = [&](int next_state, std::int64_t transition_cost) {
                    if (current_cost + transition_cost < distance[next_state])
                        queue.push({distance[next_state] = current_cost + transition_cost, next_state});
                };

                for (int next_direction = 0; next_direction < 4; ++next_direction)
                    if (auto transition_cost = costs.at(grid[row][col])[direction][next_direction]; transition_cost != INF)
                        relax(encode_state(row, col, next_direction), transition_cost);

                auto next_row = row + dr[direction], next_col = col + dc[direction];
                if (next_row >= 0 && next_row < grid_size && next_col >= 0 && next_col < grid_size)
                    relax(encode_state(next_row, next_col, opp[direction]), 1);
            }

            for (int target = 0; target < 4; ++target) {
                auto [target_row, target_col] = door_positions[target];
                distances[source][target] = distance[encode_state(target_row, target_col, target)];
            }
        }
        return distances;
    };
    auto costs = rooms | std::views::transform([&](auto const& p) { return std::pair{p.first, mundane(p.second[1])}; }) | std::ranges::to<Costs>();
    std::ranges::for_each(std::views::iota(0, LEVELS), [&](auto) {
        costs = rooms | std::views::transform([&](auto const& p) { return std::pair{p.first, recursive(p.second[0], costs)}; }) | std::ranges::to<Costs>();
    });
    std::println("{}", costs.at('T')[0][1]);
}
