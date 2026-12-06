
#include <algorithm>
#include <fstream>
#include <print>
#include <ranges>
#include <string>
#include <unordered_map>
#include <unordered_set>

using Point = std::pair<int, int>;
using Positions = std::unordered_map<int, Point>;
using Distances = std::unordered_map<int, int>;
using Transformation = std::tuple<int, int, int>;

constexpr bool PART2 = true;

std::unordered_map<int, std::vector<int>> adjacency;
std::unordered_set<int> nodeIds;

Distances bfs(int start) {
    Distances d{{start, 0}};
    std::vector<int> q{start};

    for (size_t i = 0; i < q.size(); ++i)
        for (int v : adjacency.at(q[i]))
            if (d.emplace(v, d.at(q[i]) + 1).second)
                q.push_back(v);

    return d;
}

std::pair<Positions, int> buildGrid() {
    auto corners = nodeIds
        | std::views::filter([](int n) { return adjacency.at(n).size() == 2; })
        | std::ranges::to<std::vector>();

    auto origin = corners[0];
    auto d0 = bfs(origin);

    auto size = std::ranges::max(corners | std::views::transform(
        [&](int n) { return d0.at(n); }
    )) / 2;

    auto adjacent = corners
        | std::views::filter([&](int n) { return n != origin && d0.at(n) == size; })
        | std::ranges::to<std::vector>();

    auto dx = bfs(adjacent[0]);
    auto dy = bfs(adjacent[1]);

    Positions positions;
    std::ranges::for_each(nodeIds, [&](int n) {
        auto [x, y] = Point{
            (d0.at(n) - dx.at(n) + size) / 2,
            (d0.at(n) - dy.at(n) + size) / 2
        };
        positions[n] = {x, y};
    });

    return {std::move(positions), size};
}

int main() {
    std::ifstream input("./data/day06.txt");

    std::ranges::for_each(std::views::istream<std::string>(input), [&](const auto& line) {
        auto parts = line | std::views::split('-');
        auto it = parts.begin();
        int source = std::stoi(*it++ | std::views::common | std::ranges::to<std::string>());

        nodeIds.insert(source);

        for (int target : *it | std::views::split(',') | std::views::transform([](auto part) {
            return std::stoi(part | std::views::common | std::ranges::to<std::string>());
        })) {
            nodeIds.insert(target), adjacency[source].push_back(target), adjacency[target].push_back(source);
        }
    });

    auto [positions, gridSize] = buildGrid();

    if constexpr (!PART2) {
        auto it = std::ranges::find_if(nodeIds, [&](int n) {
            return positions.at(n) == Point{gridSize / 2, gridSize / 2};
        });

        std::print("{}\n", it == nodeIds.end() ? -1 : *it);
    }
    else {
        constexpr std::array REFERENCE_IDS{1, 2, 3};
        constexpr std::array TARGET_POSITIONS{
            Point{47, 30}, Point{29, 59}, Point{56, 35}
        };

        constexpr auto transform = [](int x, int y, int orientation) -> Point {
            switch (orientation) {
                case 0: return { x,  y};
                case 1: return { y, -x};
                case 2: return {-x, -y};
                case 3: return {-y,  x};
                case 4: return {-x,  y};
                case 5: return { x, -y};
                case 6: return { y,  x};
                case 7: return {-y, -x};
            }
            return {};
        };
        
        auto orientation = [&]() -> std::optional<Transformation> {
            for (int o : std::views::iota(0, 8)) {
                auto [x, y] = positions.at(REFERENCE_IDS[0]);
                auto [tx, ty] = transform(x, y, o);
                auto dx = TARGET_POSITIONS[0].first - tx;
                auto dy = TARGET_POSITIONS[0].second - ty;

                if (std::ranges::all_of(std::views::iota(1, 3), [&](int i) {
                    auto [x, y] = positions.at(REFERENCE_IDS[i]);
                    auto [tx, ty] = transform(x, y, o);
                    return Point{tx + dx, ty + dy} == TARGET_POSITIONS[i];
                }))
                    return Transformation{dx, dy, o};
            }

            return {};
        };

        auto [dx, dy, o] = *orientation();
        auto [x, y] = positions.at(2026);
        auto [tx, ty] = transform(x, y, o);

        std::print("{},{}\n", tx + dx, ty + dy);
    }
}
