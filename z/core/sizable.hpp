#pragma once
/// @file sizable.hpp

#include <cstddef>
#include <type_traits>

namespace z::core {

/**
 * @interface sizable
 * @brief An interface for getting an object's size.
 */
template <typename T>
class sizable {
public:
	/**
	 * @brief Get the size of the object in memory.
	 * @return The number of bytes in memory this object currently consumes.
	 */
	size_t size() const noexcept {
		return static_cast<const T *>(this)->size();
	}
};

/**
 * @brief Get the size of a sizable object.
 *
 * Calls the object's size() method.
 *
 * @param object The object to get the size of.
 * @return The number of bytes in memory this object currently consumes.
 */
template <typename T>
inline typename std::enable_if<std::is_base_of<z::core::sizable<T>, T>::value, size_t>::type size(const T &object) noexcept {
	return object.size();
}

/**
 * @brief Get the size of a non-sizable object or datatype.
 *
 * Calls `sizeof()` on the object.
 *
 * @param object The object to get the size of.
 * @return The number of bytes in memory this object currently consumes.
 */
template <typename T>
inline typename std::enable_if<!std::is_base_of<z::core::sizable<T>, T>::value, size_t>::type size(const T &object) noexcept {
	return sizeof(object);
}

} // namespace z::core
