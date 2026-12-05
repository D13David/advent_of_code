
#include <array>
#include <cstdint>
#include <fstream>
#include <numeric>
#include <print>
#include <ranges>
#include <string_view>
#include <tuple>
#include <vector>

constexpr auto COLORS = std::string_view{"roygbv"};
constexpr bool PART2 = false;

int main() {
    std::ifstream input{"./data/day02.txt"};

    auto const program = std::ranges::istream_view<char>(input) | std::views::transform([](auto c) { return COLORS.find(c); }) | std::ranges::to<std::vector>();

    auto const frequencies = std::accumulate(
        program.begin(), program.end(), std::array<std::size_t, 6>{}, [](auto f, auto c) { return ++f[c], f; }
    );

    auto const indices = std::views::iota(std::size_t{}, program.size());

    auto const result = std::get<2>(std::accumulate(
        indices.begin(), indices.end(),
        std::tuple{frequencies, std::size_t{}, std::int64_t{}},
        [&](auto s, auto i) {
            auto& [f, p, d] = s;

            auto const next = [&] {
                if constexpr (!PART2) return program[i];
                else return (p + *std::ranges::find_if(
                    std::views::iota(1, 7) | std::views::reverse,
                    [&](auto n) { return f[(p + n) % 6] != 0; }
                )) % 6;
            }();

            auto const step = (next + 6 - p) % 6 + (next == p ? 6 : 0);

            --f[next];

            return std::tuple{f, next, d + static_cast<std::int64_t>(step)};
        }
    ));

    std::println("{}", result);
}