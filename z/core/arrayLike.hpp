#pragma once

#include "countable.hpp"
#include "indexable.hpp"
#include "iterable.hpp"

namespace z::core {

/**
 * @interface arrayLike
 * @brief An interface for all objects that can be both iterated over and directly indexed.
 */
template <typename T, typename ELEM_T, typename ITER_T>
class arrayLike : public countable<T>, public indexable<T, ELEM_T>, public iterable<T, ITER_T> {};

} // namespace z::core
