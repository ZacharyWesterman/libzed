#pragma once
///@file ringBuffer.hpp

#include "arrayLike.hpp"
#include "sizable.hpp"
#include <type_traits>

namespace z::core {

/**
 * @brief A custom iterator for iterating over elements in a ring buffer.
 */
template <typename T, size_t LEN>
class ringIterator {
	const T *data;
	size_t index;

public:
	/**
	 * @brief Constructor.
	 * @param data The buffer data.
	 * @param index The index in the buffer.
	 */
	ringIterator(const T *data, size_t index) : data(data), index(index) {};

	/**
	 * @brief Increment the current index.
	 * @returns This iterator after incrementing.
	 */
	ringIterator &operator++() {
		index++;
		return *this;
	}

	/**
	 * @brief Dereference operator.
	 * @return The data this iterator is pointing to.
	 */
	T operator*() {
		return data[index >= LEN ? index - LEN : index];
	}

	/**
	 * @brief Equality operator.
	 * @return True if this and other are pointing to the same index, false otherwise.
	 */
	bool operator!=(const ringIterator &other) const {
		return index != other.index;
	}
};

/**
 * @brief A ring buffer of fixed size.
 * Appending can be done indefinitely, as the index will just loop back around to the beginning.
 */
template <typename T, size_t LEN>
class ringBuffer : public sizable<ringBuffer<T, LEN>>, public arrayLike<ringBuffer<T, LEN>, const T &, ringIterator<T, LEN>> {
	T data[LEN]; // The data to store
	size_t begin_index;
	size_t count;

	static_assert(LEN > 0, "Ring buffer must contain at least 1 element.");

public:
	/// Default constructor.
	ringBuffer() noexcept : begin_index(0), count(0) {}

	/**
	 * @brief Initialize the buffer with the contents of an buffer.
	 *
	 * This allows for brace-enclosed initialization e.g.
	 * `ringBuffer<int, 3> buffer = {1, 2, 3};`
	 *
	 * @param args A list of elements to append to the buffer.
	 */
	template <typename... ARGS>
	ringBuffer(const ARGS &...args) noexcept {
		begin_index = 0;
		count = 0;
		push(args...);
	}

	/**
	 * @brief Initialize the buffer with the contents of an arbitrary iterable.
	 *
	 * This allows for intuitive initialization from arrays, generators, etc, e.g.:
	 * `ringBuffer<int, 3> buffer = range(10);`
	 *
	 * @param iter An iterable to append to the buffer.
	 */
	template <typename ITER>
	ringBuffer(const iterable<ringBuffer<T, LEN>, ITER> &iter) noexcept {
		begin_index = 0;
		count = 0;
		push(iter);
	}

	/**
	 * @brief Get the size of the object in memory.
	 * @return The number of bytes in memory this object currently consumes.
	 */
	size_t size() const noexcept {
		return sizeof(T) * LEN;
	}

	/**
	 * @brief Get the total number of items in the buffer.
	 *
	 * This will return at most the maximum buffer size.
	 *
	 * @return The number of items in the buffer.
	 */
	int length() const noexcept {
		return count;
	}

	/**
	 * @brief Get an element from the buffer.
	 *
	 * This method is used when we're not modifying the resultant value.
	 * @param index The index of the value we want.
	 * @return The value at that index.
	 */
	const T &at(int index) const noexcept {
		return data[(index - begin_index) % LEN];
	}

	/**
	 * @brief Get a modifiable element from the buffer.
	 *
	 * This method is used when we ARE modifying the resultant value.
	 * The compiler knows the difference and will use this function only when needed.
	 *
	 * @param index The index of the value we want.
	 * @return The value at that index.
	 */
	T &at(int index) noexcept {
		return data[(index - begin_index) % LEN];
	}

	/**
	 * @brief Push a value to the end of the buffer.
	 * @param value The value to append.
	 */
	void push(const T &value) noexcept {
		if (count < LEN) {
			data[begin_index + count] = value;
			count++;
		} else {
			data[begin_index] = value;
			begin_index = begin_index >= LEN - 1 ? 0 : begin_index + 1;
		}
	}

	/**
	 * @brief Append an arbitrary number of elements to the buffer.
	 * @param first The first element to append.
	 * @param args All other elements to append.
	 */
	template <typename... ARGS>
	void push(const T &first, const ARGS &...args) noexcept {
		push(first);
		push(args...);
	}

	/**
	 * @brief Append data from an arbitrary iterable to the buffer.
	 * @param iter The iterable data.
	 */
	template <typename ITER>
	void push(const iterable<ringBuffer<T, LEN>, ITER> &iter) {
		for (const auto &item : iter) {
			push(item);
		}
	}

	/**
	 * @brief Get a reference to the last item in the buffer.
	 * @return The last item.
	 */
	T &back() noexcept {
		size_t ix = begin_index + count;
		return data[ix >= LEN ? ix - LEN : ix];
	}

	/**
	 * @brief Get a const reference to the last item in the buffer.
	 * @return The last item.
	 */
	const T &back() const noexcept {
		size_t ix = begin_index + count;
		return data[ix >= LEN ? ix - LEN : ix];
	}

	/**
	 * @brief Get the last element in the buffer, or a default value if the buffer is empty.
	 * @param value The default value.
	 * @returns The last element or the default value.
	 */
	inline T back_or(const T &value) const noexcept {
		return count ? back() : value;
	}

	/**
	 * @brief Get an iterator for the first element in this object.
	 *
	 * This member function should not be used directly.
	 * It is meant for C++11's range-based for loop syntax.
	 *
	 * @return An iterator on the first element.
	 */
	ringIterator<T, LEN> begin() const noexcept {
		return ringIterator<T, LEN>(data, begin_index);
	}

	/**
	 * @brief Get an iterator after the last element of this object.
	 *
	 * This member function should not be used directly.
	 * It is meant for C++11's range-based for loop syntax.
	 *
	 * @return An iterator after the last element.
	 */
	ringIterator<T, LEN> end() const noexcept {
		return ringIterator<T, LEN>(data, begin_index + count);
	}

	/**
	 * @brief Applies a transformation function to each element of the buffer and returns a new buffer with the results.
	 *
	 * This function iterates through each element of the buffer, applies the provided lambda function,
	 * and stores the result in a new buffer of type `U`. The new buffer is returned after all elements have been processed.
	 *
	 * @tparam U The type of elements in the resulting buffer.
	 * @param lambda A function that takes a constant reference to an element of type `T` and returns an element of type `U`.
	 * @return A new buffer containing the transformed elements.
	 */
	template <typename U>
	ringBuffer<U, LEN> map(std::function<U(const T &)> lambda) const {
		ringBuffer<U, LEN> buf;
		for (const auto &item : *this) {
			buf.push(lambda(item));
		}
		return buf;
	}

	/**
	 * @brief Filters the buffer based on a predicate and returns a new buffer containing the elements that satisfy the predicate.
	 *
	 * This function iterates through the buffer, applies the given lambda function as a predicate to each element,
	 * and adds elements that satisfy the predicate to the resulting buffer.
	 *
	 * @param lambda A function that takes a constant reference to an element of type `T` and returns a boolean indicating whether
	 * the element should be included.
	 * @return A new buffer containing the elements that satisfy the predicate.
	 */
	ringBuffer filter(std::function<bool(const T &)> lambda) const {
		ringBuffer buf;
		for (const auto &item : *this) {
			if (lambda(item)) {
				buf.push(item);
			}
		}
		return buf;
	}

	/**
	 * @brief Reduces the buffer to a single value by applying a binary operation cumulatively to the elements.
	 *
	 * This function applies a binary operation (provided as a lambda) to combine the elements of the buffer into a single value.
	 * If the buffer is empty, the provided default value is returned.
	 *
	 * @param lambda A function that takes two elements of type `T` and returns their combined result of type `T`.
	 * @param defaultValue The value to return if the buffer is empty.
	 * @return The result of the reduction operation.
	 */
	T reduce(std::function<T(const T &, const T &)> lambda, const T &defaultValue = {}) const {
		if (count == 0) {
			return defaultValue;
		}

		auto result = data[0];
		for (size_t i = 1; i < count; i++) {
			auto ix = begin_index + i;
			result = lambda(result, data[ix >= LEN ? ix - LEN : ix]);
		}

		return result;
	}
};
} // namespace z::core
