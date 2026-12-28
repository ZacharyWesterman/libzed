#pragma once
///@file countable.hpp

namespace z::core {

/**
 * @interface countable
 * @brief An interface for all objects for which a number of elements can be tallied without mutating the object.
 */
template <typename T>
class countable {
	/**
	 * @brief Get the number of elements in this object.
	 * @return The number of objects in the object.
	 */
	int length() const noexcept {
		return static_cast<const T *>(this)->length();
	}
};

} // namespace z::core
