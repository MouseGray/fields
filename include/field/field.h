#pragma once

#include <cstddef>
#include <string_view>

namespace fld {

#define ENABLE_FIELDS enum { FIELDS_BASE = __COUNTER__ + 1 };

#define FIELD_IMPL(no, type, ident, name)                    \
  type ident;                                                \
                                                             \
  [[nodiscard]] static constexpr type FieldType(             \
      ::fld::FieldID<no - FIELDS_BASE>) noexcept;            \
                                                             \
  [[nodiscard]] constexpr auto& FieldRef(                    \
      ::fld::FieldID<no - FIELDS_BASE>) & noexcept {         \
    return ident;                                            \
  }                                                          \
                                                             \
  [[nodiscard]] constexpr const auto& FieldRef(              \
      ::fld::FieldID<no - FIELDS_BASE>) const& noexcept {    \
    return ident;                                            \
  }                                                          \
                                                             \
  [[nodiscard]] constexpr auto&& FieldRef(                   \
      ::fld::FieldID<no - FIELDS_BASE>) && noexcept {        \
    return std::move(ident);                                 \
  }                                                          \
                                                             \
  [[nodiscard]] constexpr const auto&& FieldRef(             \
      ::fld::FieldID<no - FIELDS_BASE>) const&& noexcept {   \
    return std::move(ident);                                 \
  }                                                          \
                                                             \
  [[nodiscard]] static constexpr std::string_view FieldName( \
      ::fld::FieldID<no - FIELDS_BASE>) noexcept {           \
    return name;                                             \
  }

#define FIELD(type, name) FIELD_IMPL(__COUNTER__, type, m##name, #name)

template <std::size_t ID>
struct FieldID {};

template <typename T, std::size_t ID>
using FieldType = decltype(T::FieldType(FieldID<ID>{}));

template <typename T, std::size_t ID, typename = void>
struct HasField : std::false_type {};

template <typename T, std::size_t ID>
struct HasField<
    T,
    ID,
    std::void_t<decltype(std::declval<T>().FieldRef(FieldID<ID>{}))>>
    : std::true_type {};

template <typename T, std::size_t ID>
inline constexpr bool HasFieldV = HasField<T, ID>::value;

template <std::size_t ID, typename T>
[[nodiscard]] constexpr auto&& FieldRef(T&& object) noexcept {
  return std::forward<T>(object).FieldRef(FieldID<ID>{});
}

template <typename T, std::size_t ID>
[[nodiscard]] constexpr std::string_view FieldName() noexcept {
  return T::FieldName(FieldID<ID>{});
}

template <typename T, std::size_t ID = 0>
[[nodiscard]] constexpr std::size_t FieldIDByName(
    std::string_view name) noexcept {
  if constexpr (HasFieldV<T, ID>)
    return FieldName<T, ID>() == name ? ID : FieldIDByName<T, ID + 1>(name);
  else
    return ID;
}

template <typename T, std::size_t ID = 0>
[[nodiscard]] constexpr std::size_t Size() noexcept {
  if constexpr (HasFieldV<T, ID>)
    return Size<T, ID + 1>();
  else
    return ID;
}

}  // namespace fld
