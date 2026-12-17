#pragma once

#include "array.hpp"
#include "string.hpp"

namespace z {
namespace core {
/**
 * @brief Split a string into an array of strings according to a specified delimiter.
 *
 * @param input The string to split into an array.
 * @param delim The delimiter that separates items.
 *
 * @return A null array if the input string has 0 characters.
 * Otherwise, an array containing all substrings between any occurring delimiters.
 *
 * @threadsafe_function_yes
 */
template <encoding E>
array<string<E>> split(const string<E> &input, const string<E> &delim = "") noexcept;

/**
 * @brief Split a string into an array of strings according to a specified character count.
 *
 * @param input The string to split into an array.
 * @param count The maximum number of characters each output string will contain.
 *
 * @return An empty array if the count is 0.
 * Otherwise, an array containing all substrings of at \b most the given length.
 *
 * @threadsafe_function_yes
 */
template <encoding E>
array<string<E>> split(const string<E> &input, unsigned int count) noexcept;

} // namespace core
} // namespace z
