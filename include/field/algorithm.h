#pragma once

#include "field.h"

namespace fld {

namespace impl {

template <typename T, typename Func, std::size_t... I>
void Foreach(T&& object, Func func, std::index_sequence<I...>) {
  (func(FieldRef<I>(std::forward<T>(object))), ...);
}

template <typename T, typename Func, std::size_t... I>
void ForeachName(T&& object, Func func, std::index_sequence<I...>) {
  (func(FieldName<std::remove_cvref_t<T>, I>()), ...);
}

template <typename T, typename Func, std::size_t... I>
void ForeachWithIndex(T&& object, Func func, std::index_sequence<I...>) {
  (func(FieldRef<I>(std::forward<T>(object)), I), ...);
}

template <typename T, typename Func, std::size_t... I>
void ForeachWithName(T&& object, Func func, std::index_sequence<I...>) {
  (func(FieldRef<I>(std::forward<T>(object)),
        FieldName<std::remove_cvref_t<T>, I>()),
   ...);
}

}  // namespace impl

template <typename T, typename Func>
void Foreach(T&& object, Func func) {
  impl::Foreach(std::forward<T>(object), func,
                std::make_index_sequence<Size<std::remove_cv_t<T>>()>{});
}

template <typename T, typename Func>
void ForeachName(T&& object, Func func) {
  impl::ForeachName(std::forward<T>(object), func,
                    std::make_index_sequence<Size<std::remove_cv_t<T>>()>{});
}

template <typename T, typename Func>
void ForeachWithIndex(T&& object, Func func) {
  impl::ForeachWithIndex(
      std::forward<T>(object), func,
      std::make_index_sequence<Size<std::remove_cv_t<T>>()>{});
}

template <typename T, typename Func>
void ForeachWithName(T&& object, Func func) {
  impl::ForeachWithName(
      std::forward<T>(object), func,
      std::make_index_sequence<Size<std::remove_cv_t<T>>()>{});
}

}  // namespace fld
