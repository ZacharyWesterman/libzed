#pragma once

namespace z {
namespace core {
/**
 * @interface indexable
 * @brief A base interface for all objects whose elements can be directly indexed.
 */
template <typename T, typename ELEM_T>
class indexable {
public:
	/**
	 * @brief Function to get the object at the given index.
	 * @param index the index of the desired object.
	 * @return The object at the given index.
	 * @see operator[](int)
	 */
	const ELEM_T at(int index) const {
		return ((const T *)this)->at(index);
	}

	/**
	 * @brief Function to get the object at the given index.
	 *
	 * Identical behavior to at(int), but allows indexing
	 * with square brackets.
	 *
	 * @param index the index of the desired object.
	 * @return The object at the given index.
	 * @see at(int)
	 */
	const ELEM_T operator[](int index) const {
		return ((const T *)this)->at(index);
	}

	/**
	 * @brief Function to get the object at the given index.
	 * @param index the index of the desired object.
	 * @return The object at the given index.
	 * @see operator[](int)
	 */
	ELEM_T at(int index) {
		return ((T *)this)->at(index);
	}

	/**
	 * @brief Function to get the object at the given index.
	 *
	 * Identical behavior to at(int), but allows indexing
	 * with square brackets.
	 *
	 * @param index the index of the desired object.
	 * @return The object at the given index.
	 * @see at(int)
	 */
	ELEM_T operator[](int index) {
		return ((T *)this)->at(index);
	}
};
} // namespace core
} // namespace z
