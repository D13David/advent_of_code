
#include <algorithm>
#include <fstream>
#include <print>
#include <ranges>
#include <vector>

constexpr bool PART2 = true;

auto main() -> int {
    std::ifstream input{"./data/day03.txt"};
    const std::vector<std::string> grid{
        std::istream_iterator<std::string>{input},
        std::istream_iterator<std::string>{}
    };

    const auto [height, width] = std::pair{
        (int)grid.size(), (int)grid.front().size()
    };

    const auto points = std::views::iota(0, height * width) | std::views::transform([=](int i) -> std::pair<int, int> { return {i / width, i % width}; });

    const auto occupied = [&](std::pair<int, int> p) {
        const auto [y, x] = p;
        return 0 <= y && y < height && 0 <= x && x < width && grid[y][x] == '#';
    };

    const auto fold_sum = [](auto&& xs) {
        return std::ranges::fold_left(xs, 0LL, std::plus{});
    };

    const auto rotate = [](std::pair<int, int> p, int dy, int dx, int sign) -> std::pair<int, int> {
        const auto [y, x] = p;
        return {y - sign * dx, x + sign * dy};
    };

    const auto paired = [&](std::pair<int, int> a, std::pair<int, int> b, int sign) {
        const auto [y, x] = a;
        const auto [Y, X] = b;
        const int dy = Y - y, dx = X - x;
        return occupied(rotate(a, dy, dx, sign)) && occupied(rotate(b, dy, dx, sign));
    };

    const auto squares = [&] {
        return fold_sum(
            points | std::views::transform([&](std::pair<int, int> p) {
                const auto [y, x] = p;

                return fold_sum(
                    std::views::iota(1, std::min(height - y, width - x))
                    | std::views::transform([&](int d) {
                        return occupied(p) &&
                               occupied({y, x + d}) &&
                               occupied({y + d, x}) &&
                               occupied({y + d, x + d});
                    })
                    | std::views::transform([](bool b) { return (int)b; })
                );
            })
        );
    };

    const auto rotated_pairs = [&] {
        return fold_sum(
            std::views::iota(0, height * width)
            | std::views::filter([&](int i) { return occupied({i / width, i % width}); })
            | std::views::transform([&](int i) {
                const std::pair<int, int> a{i / width, i % width};

                return fold_sum(
                    std::views::iota(i + 1, height * width)
                    | std::views::transform([&](int j) {
                        const std::pair<int, int> b{j / width, j % width};
                        return (int)(occupied(b) && paired(a, b, +1)) + (int)(occupied(b) && paired(a, b, -1));
                    })
                );
            })
        ) / 4;
    };

    std::print("{}\n", PART2 ? rotated_pairs() : squares());
}
