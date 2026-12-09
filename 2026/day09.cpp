#include <algorithm>
#include <array>
#include <bit>
#include <fstream>
#include <numeric>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

constexpr bool PART2 = true;

constexpr auto TILES = std::string_view{"|-F7LJ#"};
constexpr std::array CONNECTIONS{5, 10, 6, 12, 3, 9, 0};  // bit d set = connects in direction d (up, right, down, left)
constexpr std::array TIMES{2, 3, 5, 7, 11, 13};
constexpr std::array DIRECTIONS{std::pair{-1, 0}, std::pair{0, 1}, std::pair{1, 0}, std::pair{0, -1}};

int main() {
    std::ifstream input{"./data/day09.txt"};
    auto grid = std::views::istream<std::string>(input) | std::views::transform([](auto const& line) { return line | std::views::transform([](char c) { return c == '.' ? 0b111111 : 1 << TILES.find(c); }) | std::ranges::to<std::vector>(); }) | std::ranges::to<std::vector>();
    auto const [height, width] = std::pair{std::ssize(grid), std::ssize(grid[0])};
    auto const cells = std::views::cartesian_product(std::views::iota(0z, height), std::views::iota(0z, width));
    auto const traces = std::ranges::count_if(cells, [&](auto p) { auto [r, c] = p; return grid[r][c] != 1 << 6; });
    auto const refine = [&](auto const& current) {
        auto const candidates = [&](auto r, auto c) { return 0 <= r && r < height && 0 <= c && c < width ? current[r][c] : 1 << 6; };
        auto const forced = [&](auto r, auto c, int d) { return std::ranges::all_of(std::views::iota(0, 7), [&](int tile) { return !(candidates(r, c) >> tile & 1) || (CONNECTIONS[tile] >> d & 1); }); };
        auto const linked = [&](auto r, auto c, int d) { return forced(r, c, d) || forced(r + DIRECTIONS[d].first, c + DIRECTIONS[d].second, (d + 2) % 4); };
        std::vector<std::ptrdiff_t> parent(height * width), size(height * width);
        std::ranges::iota(parent, 0);
        auto const find = [&](std::ptrdiff_t i) { while (parent[i] != i) i = parent[i] = parent[parent[i]]; return i; };
        for (auto [r, c] : cells) for (int d : {1, 2}) if (r + DIRECTIONS[d].first < height && c + DIRECTIONS[d].second < width && linked(r, c, d)) parent[find(r * width + c)] = find((r + DIRECTIONS[d].first) * width + c + DIRECTIONS[d].second);
        for (auto [r, c] : cells) ++size[find(r * width + c)];
        auto next = current;
        for (auto [r, c] : cells)
            next[r][c] = std::ranges::fold_left(std::views::iota(0, 7) | std::views::filter([&](int tile) {
                return (current[r][c] >> tile & 1) && std::ranges::all_of(std::views::iota(0, 4), [&](int d) {
                    return std::ranges::any_of(std::views::iota(0, 7), [&](int neighbour) { return (candidates(r + DIRECTIONS[d].first, c + DIRECTIONS[d].second) >> neighbour & 1) && (CONNECTIONS[neighbour] >> (d + 2) % 4 & 1) == (CONNECTIONS[tile] >> d & 1); });
                }) && (!PART2 || std::ranges::all_of(std::views::iota(0, 4), [&](int d) {
                    auto const neighbour = (r + DIRECTIONS[d].first) * width + c + DIRECTIONS[d].second;
                    return !(CONNECTIONS[tile] >> d & 1) || linked(r, c, d) || find(r * width + c) != find(neighbour) || size[find(neighbour)] == traces;
                }));
            }), 0, [](int mask, int tile) { return mask | 1 << tile; });
        return next;
    };
    for (auto next = refine(grid); next != grid; next = refine(grid = next));
    std::println("{}", std::ranges::fold_left(cells | std::views::filter([&](auto p) { auto [r, c] = p; return std::has_single_bit(unsigned(grid[r][c])) && grid[r][c] < 1 << 6; }) | std::views::transform([&](auto p) { auto [r, c] = p; return TIMES[std::countr_zero(unsigned(grid[r][c]))] * (1 + r + 1000 * c); }), 0LL, std::plus{}));
}
