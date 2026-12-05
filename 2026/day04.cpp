#include <algorithm>
#include <fstream>
#include <numeric>
#include <print>
#include <ranges>
#include <string>
#include <vector>

constexpr bool PART2 = true;

int main() {
    std::ifstream input{"./data/day04.txt"};

    auto barcodes = std::ranges::istream_view<std::string>(input) | std::ranges::to<std::vector>();

    if constexpr (PART2)
        barcodes = {std::ranges::to<std::string>(barcodes | std::views::join)};

    std::println("{}", std::accumulate(barcodes.begin(), barcodes.end(), 0uz, [&](auto sum, auto&& s) {
        return sum + *std::ranges::find_if(std::views::iota(1uz, s.size() + 1), [&](auto p) {
            std::string c(p, '\0');
            return std::ranges::all_of(std::views::iota(0uz, s.size()), [&](auto i) {
                return s[i] == '?' || (c[i % p] ? c[i % p] == s[i] : (c[i % p] = s[i], true));
            });
        });
    }));
}