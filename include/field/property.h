#pragma once

#include <cstddef>
#include <string_view>

#include "property_manager.h"
#include "string.h"

namespace fld {

#define ENABLE_PROPERTIES                                                    \
public:                                                                      \
  enum { PROPERTIES_BASE = __COUNTER__ + 1 };                                \
                                                                             \
  template <::std::size_t PROPERTY_ID, typename PROPERTY_X = void>           \
  [[nodiscard]] constexpr const auto& Get() const {                          \
    return ::fld::                                                           \
        GetPropertyManagerType<::std::remove_cvref_t<decltype(*this)>>::Get< \
            PROPERTY_ID>(Field(::fld::PropertyID<PROPERTY_ID>{}));           \
  }                                                                          \
                                                                             \
  template <::fld::String PROPERTY_NAME>                                     \
  [[nodiscard]] constexpr const auto& Get() const {                          \
    return Get<::fld::IDByName<::std::remove_cvref_t<decltype(*this)>>(      \
        PROPERTY_NAME)>();                                                   \
  }                                                                          \
                                                                             \
  template <::std::size_t PROPERTY_ID, typename PROPERTY_V>                  \
  constexpr auto& Set(PROPERTY_V&& value) {                                  \
    ::fld::GetPropertyManagerType<::std::remove_cvref_t<decltype(*this)>>::  \
        Set<PROPERTY_ID>(Field(::fld::PropertyID<PROPERTY_ID>{}),            \
                         ::std::forward<PROPERTY_V>(value));                 \
    return *this;                                                            \
  }                                                                          \
                                                                             \
  template <::fld::String PROPERTY_NAME, typename PROPERTY_V>                \
  constexpr auto& Set(PROPERTY_V&& value) {                                  \
    return Set<::fld::IDByName<::std::remove_cvref_t<decltype(*this)>>(      \
        PROPERTY_NAME)>(::std::forward<PROPERTY_V>(value));                  \
  }                                                                          \
                                                                             \
  template <::std::size_t PROPERTY_ID>                                       \
  [[nodiscard]] static constexpr ::std::string_view Name() noexcept {        \
    return Name(::fld::PropertyID<PROPERTY_ID>{});                           \
  }

#define PROPERTY_IMPL(no, type, ident, name)                             \
                                                                         \
 public:                                                                 \
  static constexpr type Exists(::fld::PropertyID<no - PROPERTIES_BASE>); \
                                                                         \
  template <typename PROPERTY_X = void>                                  \
  [[nodiscard]] constexpr const type& Get##name() const {                \
    return Get<no - PROPERTIES_BASE, PROPERTY_X>();                      \
  }                                                                      \
                                                                         \
  template <typename PROPERTY_X = void>                                  \
  constexpr auto& Set##name(const type& value) {                         \
    return Set<no - PROPERTIES_BASE>(value);                             \
  }                                                                      \
                                                                         \
  template <typename PROPERTY_X = void>                                  \
  constexpr auto& Set##name(type&& value) {                              \
    return Set<no - PROPERTIES_BASE>(std::move(value));                  \
  }                                                                      \
                                                                         \
 private:                                                                \
  [[nodiscard]] constexpr type& Field(                                   \
      ::fld::PropertyID<no - PROPERTIES_BASE>) noexcept {                \
    return ident;                                                        \
  }                                                                      \
                                                                         \
  [[nodiscard]] constexpr const type& Field(                             \
      ::fld::PropertyID<no - PROPERTIES_BASE>) const noexcept {          \
    return ident;                                                        \
  }                                                                      \
                                                                         \
  [[nodiscard]] static constexpr std::string_view Name(                  \
      ::fld::PropertyID<no - PROPERTIES_BASE>) noexcept {                \
    return #name;                                                        \
  }                                                                      \
                                                                         \
 private:                                                                \
  type ident;

#define PROPERTY(type, name) PROPERTY_IMPL(__COUNTER__, type, m##name, name)

template <std::size_t ID>
struct PropertyID {};

template <typename T, typename = void>
struct IsPropertyClass : std::false_type {};

template <typename T>
struct IsPropertyClass<
        T,
        std::void_t<decltype(T::PROPERTIES_BASE)>>
        : std::true_type {};

template <typename T>
inline constexpr bool IsPropertyClassV = IsPropertyClass<T>::value;

template <typename T, std::size_t ID>
using PropertyType =
    std::remove_cvref_t<decltype(std::declval<T>().Exists(PropertyID<ID>{}))>;

template <typename T, std::size_t ID, typename = void>
struct HasProperty : std::false_type {};

template <typename T, std::size_t ID>
struct HasProperty<
    T,
    ID,
    std::void_t<decltype(std::declval<T>().Exists(PropertyID<ID>{}))>>
    : std::true_type {};

template <typename T, std::size_t ID>
inline constexpr bool HasPropertyV = HasProperty<T, ID>::value;

template <std::size_t ID, typename T, std::enable_if_t<IsPropertyClassV<T>, bool> = true>
[[nodiscard]] constexpr const auto& Get(const T& object) {
  return object.template Get<ID>();
}

template <String Name, typename T, std::enable_if_t<IsPropertyClassV<T>, bool> = true>
[[nodiscard]] constexpr const auto& Get(const T& object) {
  return object.template Get<Name>();
}

template <std::size_t ID, typename T, typename V, std::enable_if_t<IsPropertyClassV<T>, bool> = true>
constexpr void Set(T& object, V&& value) {
  object.template Set<ID>(std::forward<V>(value));
}

template <String Name, typename T, typename V, std::enable_if_t<IsPropertyClassV<T>, bool> = true>
constexpr void Set(T& object, V&& value) {
  object.template Set<Name>(std::forward<V>(value));
}

template <typename T, std::size_t ID, std::enable_if_t<IsPropertyClassV<T>, bool> = true>
[[nodiscard]] constexpr std::string_view Name() noexcept {
  return T::template Name<ID>();
}

template <typename T, std::size_t ID = 0, std::enable_if_t<IsPropertyClassV<T>, bool> = true>
[[nodiscard]] constexpr std::size_t IDByName(std::string_view name) noexcept {
  if constexpr (HasPropertyV<T, ID>)
    return Name<T, ID>() == name ? ID : IDByName<T, ID + 1>(name);
  else
    return ID;
}

template <typename T, std::size_t ID = 0, std::enable_if_t<IsPropertyClassV<T>, bool> = true>
[[nodiscard]] constexpr std::size_t Size() noexcept {
  if constexpr (HasPropertyV<T, ID>)
    return Size<T, ID + 1>();
  else
    return ID;
}

}  // namespace fld
