#pragma once
///@file iterable.hpp

namespace z::core {

/**
 * @interface iterable
 * @brief A base interface for all objects that can be iterated over.
 */
template <typename T, typename ITER_T>
class iterable {
public:
	/**
	 * @brief Get an iterator for the first element in this object.
	 *
	 * This member function should not be used directly.
	 * It is meant for C++11's range-based for loop syntax.
	 *
	 * @return An iterator on the first element.
	 */
	ITER_T begin() const noexcept {
		return static_cast<const T *>(this)->begin();
	}

	/**
	 * @brief Get an iterator after the last element of this object.
	 *
	 * This member function should not be used directly.
	 * It is meant for C++11's range-based for loop syntax.
	 *
	 * @return An iterator after the last element.
	 */
	ITER_T end() const noexcept {
		return static_cast<const T *>(this)->end();
	}
};

} // namespace z::core
