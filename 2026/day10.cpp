#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iterator>
#include <map>
#include <print>
#include <ranges>
#include <set>
#include <string>
#include <vector>

constexpr bool PART2 = true;

int main() {
    std::ifstream input{"./data/day10.txt"};
    auto const lines = std::string{std::istreambuf_iterator<char>{input}, {}} | std::views::split('\n') | std::ranges::to<std::vector<std::string>>();
    auto const regionCost = [](auto&& region) -> std::int64_t {
        auto const width = std::ssize(*region.begin());
        auto const grid = region | std::views::join | std::ranges::to<std::string>();
        auto const cells = std::views::iota(0z, std::ssize(grid));
        auto const step = [&](std::ptrdiff_t p, int d) { auto const n = p + std::array{-width, 1z, width, -1z}[d]; return grid[n] == '#' ? p : n; };
        std::vector<std::int64_t> dist(grid.size(), -1);
        auto queue = cells | std::views::filter([&](auto p) { return grid[p] == 'S'; }) | std::ranges::to<std::vector>();
        for (auto p : queue) dist[p] = 0;
        for (std::size_t i = 0; i < queue.size(); ++i)
            for (int d : std::views::iota(0, 4))
                if (auto const n = step(queue[i], d); dist[n] < 0) dist[n] = dist[queue[i]] + 1, queue.push_back(n);
        auto const robots = cells | std::views::filter([&](auto p) { return grid[p] == '@'; }) | std::ranges::to<std::vector>();
        auto const toShelter = std::views::transform([&](auto p) { return dist[p]; });
        if (!PART2) return std::ranges::fold_left(robots | toShelter, std::int64_t{0}, std::plus{});
        auto const heuristic = [&](auto const& state) { return std::ranges::max(state | toShelter); };
        std::map<std::vector<std::ptrdiff_t>, std::int64_t> best{{robots, 0}};
        std::set<std::pair<std::int64_t, std::vector<std::ptrdiff_t>>> open{{heuristic(robots), robots}};
        for (;;) {
            auto const [estimate, state] = open.extract(open.begin()).value();
            if (auto const cost = best[state]; estimate == cost) return cost;
            for (int d : std::views::iota(0, 4)) {
                auto next = state | std::views::transform([&](auto p) { return step(p, d); }) | std::ranges::to<std::vector>();
                if (auto const [it, inserted] = best.try_emplace(next, best[state] + 1); inserted || it->second > best[state] + 1)
                    open.erase({it->second + heuristic(next), next}), it->second = best[state] + 1, open.emplace(it->second + heuristic(next), std::move(next));
            }
        }
    };
    std::println("{}", std::ranges::fold_left(lines | std::views::split(std::string{}) | std::views::filter([](auto&& region) { return !std::ranges::empty(region); }) | std::views::transform(regionCost), std::int64_t{1}, std::multiplies{}));
}
