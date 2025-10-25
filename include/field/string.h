#pragma once

#include <algorithm>
#include <string_view>

namespace fld {

template <std::size_t N>
struct String {
  constexpr String(const char (&str)[N]) noexcept {
    std::copy(str, str + N, mData);
  }

  [[nodiscard]] constexpr const char* Data() const noexcept { return mData; }

  [[nodiscard]] static constexpr std::size_t Size() noexcept { return N - 1; }

  [[nodiscard]] constexpr operator std::string_view() const noexcept {
    return {Data(), Size()};
  }

  char mData[N];
};

}  // namespace fld
