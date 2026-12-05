#include <algorithm>
#include <fstream>
#include <print>
#include <ranges>
#include <unordered_map>
#include <vector>
#include <cassert>

constexpr bool PART2 = false;

int main() {
    std::ifstream inputStream{"./data/day01.txt"};
    
    auto frequencies =
        std::ranges::fold_left(
            std::ranges::istream_view<std::int64_t>(inputStream),
            std::unordered_map<std::int64_t, std::size_t>{},
            [](auto&& m, auto&& v) -> auto&& {
                return ++m[v], std::forward<decltype(m)>(m);
            }
        ) | std::views::transform([](auto&& p) { return std::pair{p.first, p.second};} ) | std::ranges::to<std::vector>();

    std::ranges::nth_element(frequencies, frequencies.begin() + 2, [](auto a, auto b) {
        return PART2 ? a.second < b.second : a.second > b.second;
    });

    std::println("{}", std::ranges::fold_left(
        frequencies | std::views::take(3) | std::views::keys, std::int64_t{1}, std::multiplies{}
    ));
}