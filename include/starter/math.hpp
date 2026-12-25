#pragma once
#include <concepts>

namespace starter {

template <std::integral T>
constexpr T add(T a, T b) noexcept {
    return a + b;
}

}  // namespace starter
