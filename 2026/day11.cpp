#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iterator>
#include <print>
#include <ranges>
#include <array>
#include <map>
#include <string>
#include <vector>

constexpr bool PART2 = true;

int main() {
    std::ifstream input{"./data/day11.txt"};
    auto const lines = std::string{std::istreambuf_iterator<char>{input}, {}} | std::views::split('\n') | std::views::filter([](auto&& line) { return !std::ranges::empty(line); }) | std::ranges::to<std::vector<std::string>>();
    auto const program = lines | std::views::transform([](auto const& line) { return line | std::views::split(' ') | std::ranges::to<std::vector<std::string>>(); }) | std::ranges::to<std::vector>();
    auto const run = [&](std::int64_t acc) {
        for (auto const& t : program) {
            if (t.size() > 5 && (t[7] == "<" ? !(acc < std::stoll(t[8])) : !(acc > std::stoll(t[8])))) continue;
            acc = t[2] == "acc" ? acc + std::stoll(t[4]) : std::stoll(t[2]) - acc;
        }
        return acc;
    };
    if (!PART2) return std::println("{}", run(2026)), 0;
    constexpr std::int64_t far = 1'000'000'000'000'000'000;
    std::vector<std::array<std::int64_t, 3>> coverage{{-far, far, 1}};
    for (auto const& t : program) {
        auto const [condLo, condHi] = t.size() <= 5 ? std::pair{-far * 2, far * 2} : t[7] == "<" ? std::pair{-far * 2, std::stoll(t[8]) - 1} : std::pair{std::stoll(t[8]) + 1, far * 2};
        std::map<std::int64_t, std::int64_t> delta;
        auto const add = [&](std::int64_t lo, std::int64_t hi, std::int64_t n) { if (lo <= hi) delta[lo] += n, delta[hi + 1] -= n; };
        for (auto const [lo, hi, n] : coverage) {
            add(lo, std::min(hi, condLo - 1), n);
            add(std::max(lo, condHi + 1), hi, n);
            if (auto const a = std::max(lo, condLo), b = std::min(hi, condHi); a <= b)
                t[2] == "acc" ? add(a + std::stoll(t[4]), b + std::stoll(t[4]), n) : add(std::stoll(t[2]) - b, std::stoll(t[2]) - a, n);
        }
        coverage.clear();
        std::int64_t running = 0;
        for (auto it = delta.begin(); std::next(it) != delta.end(); ++it)
            if ((running += it->second) != 0) coverage.push_back({it->first, std::next(it)->first - 1, running});
    }
    std::println("{}", std::ranges::fold_left(coverage | std::views::filter([](auto const& s) { return s[0] <= 2026 && 2026 <= s[1]; }) | std::views::transform([](auto const& s) { return s[2]; }), std::int64_t{0}, std::plus{}));
}
