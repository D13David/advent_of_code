#include <algorithm>
#include <cstdint>
#include <fstream>
#include <print>
#include <ranges>
#include <string>
#include <vector>

constexpr bool PART2 = true;

int main() {
    std::ifstream input{"./data/day08.txt"};
    auto const words = std::views::istream<std::string>(input) | std::ranges::to<std::vector>();
    auto const& seed = words[1];
    auto const start = std::stoull(words[4]) - 1 + (PART2 ? 100000000000000 : 0);
    auto const letter = [&](this auto const& self, std::uint64_t position) -> char {
        if (position < seed.size()) return seed[position];
        auto const step = *std::ranges::partition_point(std::views::iota(1ull, 1ull << 31), [&](auto n) { return seed.size() + n * (n + 1) / 2 <= position; });
        return self(2 * step - 2 - (position - seed.size() - step * (step - 1) / 2));
    };
    std::println("{}", std::views::iota(start, start + std::stoull(words[7])) | std::views::transform(letter) | std::ranges::to<std::string>());
}
