#include <charconv>
#include <ranges>
#include <stdexcept>
#include <string_view>

template <typename T = uint64_t> struct ParseNum {
  uint8_t base = 10;
  constexpr T operator()(auto &&rng) {
    std::string_view sv(rng);
    T value{};
    const char *last = sv.data() + sv.size();
    auto res = std::from_chars(sv.data(), last, value, base);
    if (res.ptr != last) {
      throw std::runtime_error("Failed in std::from_chars");
    }
    return value;
  }
};

struct ToStringView {
  static constexpr std::string_view operator()(auto &&r) {
    return {std::ranges::begin(r), std::ranges::end(r)};
  }
};

struct NotEmpty {
  static constexpr bool operator()(auto &&r) { return !std::ranges::empty(r); }
};
