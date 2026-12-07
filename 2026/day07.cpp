#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iterator>
#include <print>
#include <ranges>
#include <set>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

constexpr bool PART2 = true;

int main() {
    std::ifstream input{"./data/day07.txt"};

    auto const instructions = std::string{std::istreambuf_iterator<char>{input}, {}}
        | std::views::split('\n')
        | std::views::filter([](auto line) { return !line.empty(); })
        | std::views::transform([](auto line) {
              return line | std::views::split(' ') | std::views::transform([](auto word) { return word | std::ranges::to<std::string>(); }) | std::ranges::to<std::vector>();
          })
        | std::ranges::to<std::vector>();

    auto const names = instructions | std::views::join | std::views::filter([](auto const& word) { return std::isupper(word[0]); }) | std::ranges::to<std::set>() | std::ranges::to<std::vector>();
    auto const indexOf = [&](std::string const& name) { return std::ranges::lower_bound(names, name) - names.begin(); };
    auto const coordinates = [](std::string const& text) { return std::pair{std::stod(text), std::stod(text.substr(text.find(',') + 1))}; };

    // one row per instruction: coefficients for every name, followed by the x and y constants
    auto const equation = [&](std::vector<std::string> const& words) {
        std::vector<double> row(names.size() + 2);
        auto const constants = std::tie(row.end()[-2], row.back());

        if (words[2] == "at")                // A is at x,y          ->  A = (x,y)
            row[indexOf(words[0])] = 1, constants = coordinates(words[3]);
        else if (words[2] == "between")      // A is between B and C ->  2A - B - C = 0
            row[indexOf(words[0])] += 2, row[indexOf(words[3])] -= 1, row[indexOf(words[5])] -= 1;
        else                                 // A is dx,dy from B    ->  A - B = (dx,dy)
            row[indexOf(words[0])] += 1, row[indexOf(words[4])] -= 1, constants = coordinates(words[2]);

        return row;
    };

    auto matrix = instructions | std::views::transform(equation) | std::ranges::to<std::vector>();

    // Gauss-Jordan elimination: afterwards every determined name has a row with a single 1 in its column
    auto rank = 0uz;
    for (auto const column : std::views::iota(0uz, names.size())) {
        auto const pivot = std::ranges::max_element(matrix | std::views::drop(rank), {}, [&](auto const& row) { return std::abs(row[column]); });
        if (pivot == matrix.end() || std::abs((*pivot)[column]) < 1e-9) continue;

        std::ranges::iter_swap(pivot, matrix.begin() + rank);
        auto& top = matrix[rank++];
        std::ranges::transform(top, top.begin(), [divisor = top[column]](double value) { return value / divisor; });

        for (auto& row : matrix)
            if (&row != &top && row[column] != 0)
                std::ranges::transform(row, top, row.begin(), [factor = row[column]](double value, double pivotValue) { return value - factor * pivotValue; });
    }

    auto const target = indexOf(PART2 ? "X" : "SHOVEL");
    auto const& solution = *std::ranges::find_if(matrix, [&](auto const& row) { return std::abs(row[target]) > 0.5; });

    std::println("{},{}", std::lround(solution.end()[-2]), std::lround(solution.back()));
}
