
#include <algorithm>
#include <bitset>
#include <print>
#include <ranges>
#include <string>
#include <vector>
#include <fstream>

constexpr bool PART2 = true;

auto press(uint64_t value, std::string_view button) {
    auto result = [&]() -> uint64_t {
        if (button == "oct")  return std::stoull(std::format("{:o}", value));
        if (button == "bksp") return value / 10;
        if (button[0] == '*') return value * (button[1] - '0');
        if (button[0] == '/') return value / (button[1] - '0');
        if (button[1] == '-') return std::stoull(
            std::to_string(value)
                | std::views::transform([&](char digit) { return digit == button[0] ? button[3] : digit; })
                | std::ranges::to<std::string>()
        );
        return value ? value * 10 + button[0] - '0' : uint64_t(button[0] - '0');
    }();

    return result <= 9999 ? result : value;
}

int main() {
    std::ifstream input{"./data/day05.txt"};
    const auto buttons = std::ranges::istream_view<std::string>(input)
        | std::views::transform([](auto s) { return s.substr(1, s.size() - 2); })
        | std::ranges::to<std::vector>();

    std::bitset<10000> seen{1};
    std::vector<uint64_t> cur{0};
    std::ranges::for_each(std::views::iota(0, PART2 ? 10000 : 3) | std::views::take_while([&](auto) { return !cur.empty(); }), [&](auto) {
            cur = cur | std::views::transform([&](auto n) { return buttons | std::views::transform([=](auto b) { return press(n, b); }); })
                | std::views::join
                | std::views::filter([&](auto n) { return !seen[n]; })
                | std::views::filter([&](auto n) { return seen.set(n), true; })
                | std::ranges::to<std::vector>();
        }
    );

    std::print("{}\n", std::ranges::fold_left(
        std::views::iota(0, 10000) | std::views::filter([&](auto n) { return seen[n]; }), uint64_t{}, std::plus{}
    ));
}
