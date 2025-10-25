#pragma once

#include <utility>

namespace fld {

template <typename T>
struct PropertyManager {
  using PROPERTY_MANAGER = T;
};

struct DefaultPropertyManager : PropertyManager<DefaultPropertyManager> {
  template <std::size_t ID, typename V>
  [[nodiscard]] static constexpr const V& Get(const V& value) noexcept {
    return value;
  }

  template <std::size_t ID, typename F, typename V>
  static constexpr void Set(F& field, V&& value) {
    field = std::forward<V>(value);
  }
};

namespace impl {

template <typename T, typename = void>
struct GetPropertyManagerType {
  using Type = DefaultPropertyManager;
};

template <typename T>
struct GetPropertyManagerType<T, std::void_t<typename T::PROPERTY_MANAGER>> {
  using Type = T::PROPERTY_MANAGER;
};

}  // namespace impl

template <typename T>
using GetPropertyManagerType = impl::GetPropertyManagerType<T>::Type;

}  // namespace fld
