#include <algorithm>
#include <exception>
#include <functional>
#include <print>
#include <ranges>
#include <string_view>
#include <vector>

#include "common.hpp"

constexpr char raw_file[] = {
#embed "../inputs/day_1.txt"
};

constexpr std::string_view text{raw_file, sizeof(raw_file)};

int main() {
  try {
    auto nums = text
                | std::views::split('\n')
                | std::views::transform(ToStringView{})
                | std::views::filter(NotEmpty{})
                | std::views::transform(ParseNum{})
                | std::ranges::to<std::vector>();

    std::ranges::sort(nums);

    auto freq_pairs
        = nums
          | std::views::chunk_by(std::ranges::equal_to{})
          | std::views::transform([](auto &&chunk) {
              return std::pair(std::ranges::distance(chunk), chunk.front());
            })
          | std::ranges::to<std::vector>();

    constexpr size_t n = 3;
    auto k = std::min<size_t>(n, freq_pairs.size());
    std::ranges::partial_sort(freq_pairs, freq_pairs.begin() + k,
                              std::ranges::greater{});
    auto top_3 = freq_pairs
                 | std::views::take(k)
                 | std::views::values
                 | std::ranges::to<std::vector>();

    auto result_1 = std::ranges::fold_left(top_3, 1, std::multiplies{});
    std::println("Part 1: {}", result_1);

    std::ranges::partial_sort(freq_pairs, freq_pairs.begin() + k,
                              std::ranges::less{});
    auto bottom_3 = freq_pairs
                    | std::views::take(k)
                    | std::views::values
                    | std::ranges::to<std::vector>();

    auto result_2 = std::ranges::fold_left(bottom_3, 1, std::multiplies{});

    std::println("Part 2: {}", result_2);

  } catch (std::exception &e) {
    std::println("Failed with exception: {}", e.what());
    return 1;
  }
  return 0;
}
