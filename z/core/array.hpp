#pragma once

#include <algorithm>
#include <functional>
#include <initializer_list>
#include <optional>
#include <random>
#include <stdexcept>
#include <vector>

#include "arrayLike.hpp"
#include "compare.hpp"
#include "sizable.hpp"
#include "typeChecks.hpp"

#ifdef __has_include
#if __has_include(<cereal/cereal.hpp>)
#include <cereal/archives/json.hpp>
#include <cereal/archives/xml.hpp>
#endif
#endif

namespace z {
namespace core {
/**
 * @brief A wrapper for std::vector.
 *
 * This class is a wrapper for the std::vector class
 * that adds ease of use and hides implementation from the user.
 *
 * /note This will only compile for objects that are copyable.
 * Use std::vector for non-copyable objects.
 *
 * @see refArray
 * @see sortedArray
 * @see sortedRefArray
 */
template <typename T>
class array : public sizable, public arrayLike<const T &, T *> {
private:
	/**
	 * @brief A struct for listing {index, value} pairs in an array.
	 * @tparam U The type of the data.
	 */
	template <typename U>
	struct enumeration {
		/// @brief A pointer to the start of the raw array data.
		U *data;
		/// @brief The array length.
		int length;

		/// @brief A sub-struct for iterating over the enumeration.
		struct iterator {
			/// @brief A pointer to the start of the raw array data.
			U *data;
			/// @brief The current index in the array.
			int index;

			/**
			 * @brief Increment operator.
			 * @returns This iterator after incrementing;
			 */
			iterator &operator++() noexcept {
				index++;
				return *this;
			}

			/**
			 * @brief Dereference operator.
			 * @returns A pair of {index, value} from the array.
			 */
			std::pair<int, U &> operator*() noexcept {
				return {index, data[index]};
			}

			/**
			 * @brief Comparison operator.
			 * @param other The iterator to compare against.
			 * @returns True if they are the same, false if different.
			 */
			bool operator!=(const iterator &other) const noexcept {
				return index != other.index;
			}
		};

		/**
		 * @brief Get an iterator pointing to the beginning of the array.
		 * @returns The starting iterator.
		 */
		inline iterator begin() noexcept {
			return {data, 0};
		}

		/**
		 * @brief Get an iterator pointing after the end of the array.
		 * @returns The ending iterator.
		 */
		inline iterator end() noexcept {
			return {data, length};
		}
	};

protected:
	/// The data in the array.
	std::vector<T> array_data;

	/**
	 * @brief Helper function for single object initialization.
	 * @param arg1 The object to initialize the array with.
	 */
	inline void init(const T &arg1) {
		add(arg1);
	}

	/**
	 * @brief Helper function for brace-enclosed list initialization.
	 * @param arg1 The first object to add to the array.
	 * @param args Any following objects to add to the array.
	 */
	template <typename... Args>
	inline void init(const T &arg1, const Args &...args) {
		add(arg1);
		init(args...);
	}

	/**
	 * @brief Check if two objects are equal.
	 *
	 * This member function allows object comparison to be
	 * different for different array types (e.g. reference arrays
	 * will need to sort by value after dereference).
	 *
	 * @param arg1 First object to compare.
	 * @param arg2 Second object to compare.
	 *
	 * @return True if the objects are equal, false otherwise.
	 */
	virtual bool eq(const T &arg1, const T &arg2) const {
		return equals(arg1, arg2);
	}

	/**
	 * @brief Check if one object is greater than another.
	 *
	 * This member function allows object comparison to be
	 * different for different array types (e.g. reference arrays
	 * will need to sort by value after dereference).
	 *
	 * @param arg1 First object to compare.
	 * @param arg2 Second object to compare.
	 *
	 * @return True if arg1 is greater than arg2, false otherwise.
	 */
	virtual bool gt(const T &arg1, const T &arg2) const {
		return greater(arg1, arg2);
	}

	/**
	 * @brief Check if one object is less than another.
	 *
	 * This member function allows object comparison to be
	 * different for different array types (e.g. reference arrays
	 * will need to sort by value after dereference).
	 *
	 * @param arg1 First object to compare.
	 * @param arg2 Second object to compare.
	 *
	 * @return True if arg1 is less than arg2, false otherwise.
	 */
	virtual bool lt(const T &arg1, const T &arg2) const {
		return lesser(arg1, arg2);
	}

	/**
	 * @brief Find the index of an object in the array with a predicate.
	 * @param predicate The predicate to apply to each index/item pair. If it returns true, the object is found.
	 * @param start The starting index, inclusive. If negative, offset is backwards from the end of the array.
	 * @param end The ending index, exclusive. If negative, offset is backwards from the end of the array.
	 * @return The first index that the object was found at.
	 * @b -1 if it was not found.
	 */
	virtual int getIndexOf(std::function<bool(int, const T &)> predicate, int start, int end) const {
		int increment = start < end ? 1 : -1;
		for (int i = start; i != end; i += increment) {
			if (predicate(i, array_data[i])) {
				return i;
			}
		}
		return -1;
	}

	/**
	 * @brief Find the index of an object in the array with a predicate.
	 * @param predicate The predicate to apply to each item. If it returns true, the object is found.
	 * @param start The starting index, inclusive. If negative, offset is backwards from the end of the array.
	 * @param end The ending index, exclusive. If negative, offset is backwards from the end of the array.
	 * @return The first index that the object was found at.
	 * @b -1 if it was not found.
	 */
	virtual int getIndexOf(std::function<bool(const T &)> predicate, int start, int end) const {
		return getIndexOf([&predicate](int, const T &item) { return predicate(item); }, start, end);
	}

	/**
	 * @brief Find the index of an object in the array by value.
	 * @param object The value to search for.
	 * @param start The starting index, inclusive. If negative, offset is backwards from the end of the array.
	 * @param end The ending index, exclusive. If negative, offset is backwards from the end of the array.
	 * @return The first index that the object was found at.
	 * @b -1 if it was not found.
	 */
	virtual int getIndexOf(const T &object, int start, int end) const {
		return getIndexOf([&object, this](int, const T &item) { return eq(item, object); }, start, end);
	}

public:
	/// Default constructor.
	array() {}

	/// Copy constructor
	array(const array &other);

	/// Copy from std::vector
	array(const std::vector<T> &other);

	/**
	 * @brief List-initialized constructor.
	 *
	 * Constructs the array with an arbitrary
	 * number of elements already contained.<BR>
	 *
	 * @b Syntax: array<T> X {arg1, arg2, ...};
	 * array<T> X = {arg1, arg2, ...};
	 *
	 * @param arg1 initializing data.
	 * @param args cont. initializing data.
	 */
	template <typename... Args>
	array(const T &arg1, const Args &...args);

	/**
	 * @brief Construct from a generic initializer list
	 *
	 * @param other The list to initialize this array with.
	 */
	array(const std::initializer_list<T> &other) : array_data(other) {}

	/// Destructor
	virtual ~array() {}

	/// Clear the data in the array.
	inline void clear();

	/**
	 * @brief Get a pointer to the raw array data.
	 * @returns A pointer to the data.
	 */
	inline T const *raw() const {
		return array_data.data();
	}

	/**
	 * @brief Get the last element in the array.
	 * @returns The last element.
	 */
	inline const T &back() const {
		return array_data.back();
	}

	/**
	 * @brief Get the last element in the array.
	 * @returns The last element.
	 */
	inline T &back() {
		return array_data.back();
	}

	/**
	 * @brief Get the last element in the array, or a default value if the array is empty.
	 * @param value The default value.
	 * @returns The last element or the default value.
	 */
	inline T back_or(const T &value) const {
		return array_data.size() ? array_data.back() : value;
	}

	/**
	 * @brief Increase the space allocated for this array.
	 *
	 * If this array currently has fewer than newSize elements allocated,
	 * enough space is reallocated to hold at least that many characters.
	 *
	 * @param newSize The minimum number of elements this array should be able to contain.
	 */
	void increase(int newSize) noexcept {
		array_data.reserve(newSize);
	}

	/**
	 * @brief Add an object to the array.
	 *
	 * Adds the given data to a position in the array. That
	 * position is up to implementation.
	 *
	 * @param object the data to add to the array.
	 *
	 * @return The index where the inserted object now resides.
	 * @see push()
	 * @see append()
	 */
	virtual int add(const T &object) {
		array_data.push_back(object);

		return (array_data.size() - 1);
	}

	/**
	 * @brief Add another array to this array.
	 *
	 * Copies the contents of another array and
	 * appends them to the end of this array.
	 *
	 * @param other the array to copy from.
	 * @see push()
	 * @see append()
	 */
	void add(const array &other) noexcept {
		for (auto i : other.array_data) {
			array_data.push_back(i);
		}
	}

	/**
	 * @brief Add an object to the array.
	 *
	 * Adds the given data to a position in the array. That
	 * position is up to implementation.
	 *
	 * @param object the data to add to the array.
	 *
	 * @return The index where the inserted object now resides.
	 * @see push()
	 * @see append()
	 */
	inline int push(const T &object) noexcept {
		return add(object);
	}

	/**
	 * @brief Add another array to this array.
	 *
	 * Copies the contents of another array and
	 * appends them to the end of this array.
	 *
	 * @param other the array to copy from.
	 * @see push()
	 * @see append()
	 */
	inline void push(const array &other) noexcept {
		add(other);
	}

	/**
	 * @brief Remove the last element from this array, returning it.
	 *
	 * @return The last element on the array before popping.
	 * @exception std::out_of_range if there are no elements in the array.
	 */
	[[nodiscard]] T pop() {
		if (!length()) {
			throw std::out_of_range("No more elements in array.");
		}

		T element = at(length() - 1);
		array_data.pop_back();
		return element;
	}

	/**
	 * @brief Remove the last element from this array.
	 */
	inline void try_pop() {
		if (length()) {
			array_data.pop_back();
		}
	}

	/**
	 * @brief Remove the last element from this array, returning it, or a default value if empty.
	 * @param value The default value.
	 * @return The last element on the array before popping.
	 */
	T pop_or(const T &value) {
		if (!length()) {
			return value;
		}

		T element = at(length() - 1);
		array_data.pop_back();
		return element;
	}

	/**
	 * @brief Insert an object into the array.
	 *
	 * Inserts an object into the given index in the array, if possible.
	 * If the index is negative, insert starting at the end of the array.
	 * (e.g. -1 inserts at the end, -2 inserts *before* the last element, etc.)
	 *
	 * @param object the data to add to the array.
	 * @param index the index in the array to insert the object.
	 *
	 * @return A reference to this array after modification.
	 */
	array &insert(const T &object, int index);

	/**
	 * @brief Insert another array into this array.
	 *
	 * Inserts all elements into the given index in the array, if possible.
	 * If the index is negative, insert starting at the end of the array.
	 * (e.g. -1 inserts at the end, -2 inserts *before* the last element, etc.)
	 *
	 * @param other The data to add to the array.
	 * @param index the index in the array to insert the object.
	 *
	 * @return A reference to this array after modification.
	 */
	array &insert(const array &other, int index);

	void append(const T &);

	array &remove(int);
	array &remove(int, int);

	array &replace(int, int, const T &);
	array &replace(int, int, const array<T> &);

	/**
	 * @brief Get a contiguous subset of the elements in the array.
	 *
	 * Copies `count` elements from the array, starting at `index`.
	 * If `index` is negative, offsets that many elements from the end
	 * of the array (e.g. -1 is the last element, -2 is the second to last, etc).
	 * If `count` is negative, then `index` is treated as the *last* element in the subset.
	 *
	 * @param index the index of the first object to copy.
	 * @param count the number of objects to copy.
	 *
	 * @return A subset of the main array.
	 */
	array subset(int index, int count) const;

	/**
	 * @brief Get the size of the array.
	 *
	 * @return The (approximate) number of bytes the array consumes.
	 */
	size_t size() const noexcept override;

	/**
	 * @brief Get the length of the array.
	 *
	 * @return The number of objects in the array.
	 */
	int length() const noexcept override;

	T &at(int);
	const T &at(int) const override;

	/**
	 * @brief Get the object at the given index, or a default value if the index is out of range.
	 * @param index The index of the desired object.
	 * @param value The default value.
	 * @returns The object at the given index, or the default value.
	 */
	inline T at_or(int index, const T &value) const {
		return length() > index ? at(index) : value;
	}

	/**
	 * @brief Function to get the object at the given index.
	 *
	 * Identical behavior to at(int), but allows indexing
	 * with square brackets.
	 *
	 * @note This function is used when mutation of an object is not needed.
	 *
	 * @param index the index of the desired object.
	 * @return A const reference to the object at the given index.
	 * @see at(int)
	 */
	inline const T &operator[](int index) const override {
		return at(index);
	}

	/**
	 * @brief Function to get the object at the given index.
	 *
	 * Identical behavior to at(int), but allows indexing
	 * with square brackets.
	 *
	 * @note This function is used when mutation of an object is needed.
	 *
	 * @param index the index of the desired object.
	 * @return A reference to the object at the given index.
	 * @see at(int)
	 */
	inline T &operator[](int index) {
		return at(index);
	}

	/**
	 * @brief Find the first index of an object in the array.
	 *
	 * Locates the desired index using either exact object comparison or a predicate to apply to each item.
	 * The actual searching algorithm may differ based on whether the array is guaranteed to be sorted.
	 *
	 * Possible types for valueOrPredicate are:
	 *
	 * - `const T& object` - Search by comparing each object in the array to this object.
	 *
	 * - `fn(const T& object) -> bool` - Run this function on each object; if it returns true, the object is found.
	 *
	 * - `fn(int index, const T& object) -> bool` - Run this function on each index/object pair; if it returns true, the object is found.
	 *
	 * @param valueOrPredicate The value or predicate to search with.
	 * @param start The starting index, inclusive. If negative, offset is backwards from the end of the array.
	 * @param end The ending index, exclusive. If negative, offset is backwards from the end of the array.
	 *
	 * @return The first index that the object was found at.
	 * @b -1 if it was not found.
	 */
	template <typename U>
	inline int find(U valueOrPredicate, int start = 0, int end = -1) const {
		return getIndexOf(valueOrPredicate, start < 0 ? length() + start : start, end < 0 ? length() + end + 1 : end);
	}

	/**
	 * @brief Find the last index of an object in the array.
	 *
	 * Locates the desired index using either exact object comparison or a predicate to apply to each item.
	 * The actual searching algorithm may differ based on whether the array is guaranteed to be sorted.
	 *
	 * Possible types for valueOrPredicate are:
	 *
	 * - `const T& object` - Search by comparing each object in the array to this object.
	 *
	 * - `fn(const T& object) -> bool` - Run this function on each object; if it returns true, the object is found.
	 *
	 * - `fn(int index, const T& object) -> bool` - Run this function on each index/object pair; if it returns true, the object is found.
	 *
	 * @param valueOrPredicate The value or predicate to search with.
	 * @param start The starting index, inclusive. If negative, offset is backwards from the end of the array.
	 * @param end The ending index, exclusive. If negative, offset is backwards from the end of the array.
	 *
	 * @return The last index that the object was found at.
	 * @b -1 if it was not found.
	 */
	template <typename U>
	inline int findLast(U valueOrPredicate, int start = 0, int end = -1) const {
		return getIndexOf(valueOrPredicate, end < 0 ? length() + end : end - 1, (start < 0 ? length() + start : start) + 1);
	}

	/**
	 * @brief Find and return the first occurrence of an object in the array, if it exists.
	 *
	 * Locates the desired index using either exact object comparison or a predicate to apply to each item.
	 * The actual searching algorithm may differ based on whether the array is guaranteed to be sorted.
	 *
	 * Possible types for valueOrPredicate are:
	 *
	 * - `const T& object` - Search by comparing each object in the array to this object.
	 *
	 * - `fn(const T& object) -> bool` - Run this function on each object; if it returns true, the object is found.
	 *
	 * - `fn(int index, const T& object) -> bool` - Run this function on each index/object pair; if it returns true, the object is found.
	 *
	 * @param valueOrPredicate The value or predicate to search with.
	 * @param start The starting index, inclusive. If negative, offset is backwards from the end of the array.
	 * @param end The ending index, exclusive. If negative, offset is backwards from the end of the array.
	 *
	 * @return The located item, if it was found.
	 */
	template <typename U>
	inline std::optional<T> get(U valueOrPredicate, int start = 0, int end = -1) const {
		int ix = find(valueOrPredicate, start, end);
		if (ix > -1) {
			return array_data[ix];
		}
		return {};
	}

	/**
	 * @brief Find and return the last occurrence of an object in the array, if it exists.
	 *
	 * Locates the desired index using either exact object comparison or a predicate to apply to each item.
	 * The actual searching algorithm may differ based on whether the array is guaranteed to be sorted.
	 *
	 * Possible types for valueOrPredicate are:
	 *
	 * - `const T& object` - Search by comparing each object in the array to this object.
	 *
	 * - `fn(const T& object) -> bool` - Run this function on each object; if it returns true, the object is found.
	 *
	 * - `fn(int index, const T& object) -> bool` - Run this function on each index/object pair; if it returns true, the object is found.
	 *
	 * @param valueOrPredicate The value or predicate to search with.
	 * @param start The starting index, inclusive. If negative, offset is backwards from the end of the array.
	 * @param end The ending index, exclusive. If negative, offset is backwards from the end of the array.
	 *
	 * @return The located item, if it was found.
	 */
	template <typename U>
	inline std::optional<T> getLast(U valueOrPredicate, int start = 0, int end = -1) const {
		int ix = findLast(valueOrPredicate, start, end);
		if (ix > -1) {
			return array_data[ix];
		}
		return {};
	}

	/**
	 * @brief Remove the last occurrence of an object in the array, if it exists.
	 *
	 * Locates the desired index using either exact object comparison or a predicate to apply to each item.
	 * The actual searching algorithm may differ based on whether the array is guaranteed to be sorted.
	 *
	 * Possible types for valueOrPredicate are:
	 *
	 * - `const T& object` - Search by comparing each object in the array to this object.
	 *
	 * - `fn(const T& object) -> bool` - Run this function on each object; if it returns true, the object is found.
	 *
	 * - `fn(int index, const T& object) -> bool` - Run this function on each index/object pair; if it returns true, the object is found.
	 *
	 * @param valueOrPredicate The value or predicate to search with.
	 *
	 * @return True if the object was found and removed, false if not found.
	 */
	template <typename U>
	inline bool removeLast(U valueOrPredicate) {
		const auto ix = findLast(valueOrPredicate);
		if (ix > -1) {
			remove(ix);
		}
		return ix > -1;
	}

	/**
	 * @brief Check if a given object is in the array.
	 *
	 * @param object the object to search for.
	 *
	 * @return \b true if the object was found in the array, \b false otherwise.
	 */
	inline bool contains(const T &object) const noexcept {
		return find(object) > -1;
	}

	/**
	 * @brief Check if an element in the array satisfies a given predicate.
	 *
	 * Locates the relevant element using a linear search,
	 * as the search condition may not be ordered in the same way the elements are.
	 *
	 * @param predicate The predicate to run on each element.
	 *
	 * @return \b true if the predicate returned true on one of the elements, \b false otherwise.
	 */
	inline bool contains(std::function<bool(const T &)> predicate) const {
		return find(predicate) > -1;
	}

	/**
	 * @brief Check if an element in the array satisfies a given predicate.
	 *
	 * Locates the relevant element using a linear search,
	 * as the search condition may not be ordered in the same way the elements are.
	 *
	 * @param predicate The predicate to run on each pair of index and element.
	 *
	 * @return \b true if the predicate returned true on one of the elements, \b false otherwise.
	 */
	inline bool contains(std::function<bool(int, const T &)> predicate) const {
		return find(predicate) > -1;
	}

	/**
	 * @brief Sort the array based on default comparison operator.
	 *
	 * Sorts the array in-place, mutating existing values.
	 */
	inline void sort() noexcept {
		sort(*this);
	}

	/**
	 * @brief Sort the array based on an arbitrary function.
	 *
	 * Sorts the array in-place, mutating existing values.
	 *
	 * @param lambda A function that takes two elements, and returns \b true if the first item comes before the second (e.g. A less than B).
	 */
	void sort(std::function<bool(const T &, const T &)> lambda) noexcept {
		std::sort(array_data.begin(), array_data.end(), lambda);
	}

	/**
	 * @brief Sort the array based on default comparison operator.
	 *
	 * Creates a new, sorted version of the array, without mutating existing values.
	 *
	 * @return A copy of this array, sorted.
	 */
	array sorted() const noexcept {
		auto new_array = *this;
		new_array.sort();
		return new_array;
	}

	/**
	 * @brief Sort the array based on an arbitrary function.
	 *
	 * Creates a new, sorted version of the array, without mutating existing values.
	 *
	 * @param lambda A function that takes two elements, and returns \b true if the first item comes before the second (e.g. A less than B).
	 * @return A copy of this array, sorted.
	 */
	array sorted(std::function<bool(const T &, const T &)> lambda) const noexcept {
		auto new_array = *this;
		new_array.sort(lambda);
		return new_array;
	}

	/**
	 * @brief Shuffle the elements of the array into a random order.
	 * @threadsafe_member_no
	 *
	 * Shuffles the array in-place, mutating existing values.
	 */
	virtual void shuffle() noexcept {
		std::random_device device;
		std::mt19937 generator(device());
		std::shuffle(array_data.begin(), array_data.end(), generator);
	}

	/**
	 * @brief Shuffle the elements of the array into a random order.
	 * @threadsafe_member_yes
	 *
	 * Creates a new, shuffled version of the array, without mutating existing values.
	 *
	 * @return A copy of this array, shuffled.
	 */
	array shuffled() const noexcept {
		auto new_array = *this;
		new_array.shuffle();
		return new_array;
	}

	/**
	 * @brief Reverse the order of all elements in the array.
	 * @threadsafe_member_no
	 *
	 * Reverses the array in-place, mutating existing values.
	 */
	virtual void reverse() noexcept {
		const auto len = length();
		for (int i = 0; i < (len / 2); ++i) {
			std::swap(array_data[i], array_data[len - 1 - i]);
		}
	}

	/**
	 * @brief Reverse the order of all elements in the array.
	 * @threadsafe_member_yes
	 *
	 * Creates a new, reversed version of the array, without mutating existing values.
	 *
	 * @return A copy of this array, reversed.
	 */
	array reversed() const noexcept {
		auto new_array = *this;
		new_array.reverse();
		return new_array;
	}

	array &operator=(const array &other);
	array &operator=(const std::initializer_list<T> &other);

	bool operator==(const array &other) const;
	bool operator>(const array &other) const;
	bool operator<(const array &other) const;
	inline bool operator!=(const array &other) const;
	inline bool operator>=(const array &other) const;
	inline bool operator<=(const array &other) const;

	/**
	 * @brief Callable operator.
	 *
	 * This is used to compare array elements for sorting.
	 *
	 * @param arg1 The first element to compare.
	 * @param arg2 The second element to compare.
	 * @return \b true if arg1 is greater than arg2.
	 */
	virtual bool operator()(const T &arg1, const T &arg2) const;

	/**
	 * @brief Check if an index is within the bounds of the array.
	 *
	 * @param index the index to check.
	 *
	 * @return \b True if the given index is within array bounds.
	 * @b False otherwise.
	 */
	bool isValid(int index) const;

	/**
	 * @brief Swap two elements in an array.
	 *
	 * @param index1 The index of the first element to swap.
	 * @param index2 The index of the second element to swap.
	 * @return A reference to this object, to allow for method chaining.
	 * @exception std::out_of_range if either of the indexes is an invalid index.
	 */
	array &swap(int index1, int index2);

	/**
	 * @brief Applies a transformation function to each element of the array and returns a new array with the results.
	 *
	 * This function iterates through each element of the array, applies the provided lambda function,
	 * and stores the result in a new array of type `U`. The new array is returned after all elements have been processed.
	 *
	 * @tparam U The type of elements in the resulting array.
	 * @param lambda A function that takes a constant reference to an element of type `T` and returns an element of type `U`.
	 * @return A new array containing the transformed elements.
	 */
	template <typename U>
	array<U> map(std::function<U(const T &)> lambda) const;

	/**
	 * @brief Filters the array based on a predicate and returns a new array containing the elements that satisfy the predicate.
	 *
	 * This function iterates through the array, applies the given lambda function as a predicate to each element,
	 * and adds elements that satisfy the predicate to the resulting array.
	 *
	 * @param lambda A function that takes a constant reference to an element of type `T` and returns a boolean indicating whether
	 * the element should be included.
	 * @return A new array containing the elements that satisfy the predicate.
	 */
	array filter(std::function<bool(const T &)> lambda) const;

	/**
	 * @brief Reduces the array to a single value by applying a binary operation cumulatively to the elements.
	 *
	 * This function applies a binary operation (provided as a lambda) to combine the elements of the array into a single value.
	 * If the array is empty, the provided default value is returned.
	 *
	 * @param lambda A function that takes two elements of type `T` and returns their combined result of type `T`.
	 * @param defaultValue The value to return if the array is empty.
	 * @return The result of the reduction operation.
	 */
	T reduce(std::function<T(const T &, const T &)> lambda, const T &defaultValue = {}) const;

	/**
	 * @see map()
	 *
	 * @copydoc map()
	 */
	template <typename U>
	inline array<U> operator|(std::function<U(T)> lambda) noexcept {
		return map<U>(lambda);
	}

	/**
	 * @see map()
	 *
	 * @copydoc map()
	 */
	template <typename U>
	inline array<U> operator|(U (*lambda)(T)) noexcept {
		return map<U>(lambda);
	}

	/**
	 * @see filter()
	 *
	 * @copydoc filter()
	 */
	inline array operator&&(std::function<T(const T &)> lambda) noexcept {
		return filter(lambda);
	}

	/**
	 * @see reduce()
	 *
	 * @brief Reduces the array to a single value by applying a binary operation cumulatively to the elements.
	 *
	 * This function applies a binary operation (provided as a lambda) to combine the elements of the array into a single value.
	 * If the array is empty, a default value (created via the default `{}` constructor) is returned.
	 *
	 * @param lambda A function that takes two elements of type `T` and returns their combined result of type `T`.
	 * @return The result of the reduction operation.
	 */
	inline T operator>>(std::function<T(const T &, const T &)> lambda) {
		return reduce(lambda);
	}

	/**
	 * @brief Get a random element from the array.
	 * @threadsafe_member_yes
	 *
	 * Selects a random element from the array, if one exists.
	 *
	 * @return A random element from the array.
	 * @exception std::out_of_range if the array is empty.
	 */
	T randomElement() const {
		if (array_data.empty()) {
			throw std::out_of_range("Array is empty");
		}

		std::random_device device;
		std::mt19937 generator(device());
		std::uniform_int_distribution<int> distribution(0, array_data.size() - 1);
		return array_data[distribution(generator)];
	}

	/**
	 * @brief Get N random elements from the array.
	 * @threadsafe_member_yes
	 *
	 * Selects up to N random elements from the array.
	 * If N is greater than the size of the array, all elements are returned in a random order.
	 *
	 * @param count The number of random elements to select.
	 * @return A new array containing the selected random elements.
	 */
	array randomElements(int count) const noexcept {
		if (array_data.empty()) {
			return array();
		}

		std::random_device device;
		std::mt19937 generator(device());
		std::uniform_int_distribution<int> distribution(0, array_data.size() - 1);

		const int numElements = std::min(count, length());

		array randomArray;
		randomArray.increase(numElements);
		for (int i = 0; i < numElements; ++i) {
			randomArray.push(array_data[distribution(generator)]);
		}

		return randomArray;
	}

	/**
	 * @brief Zip this array with another array.
	 *
	 * This function combines two arrays into a single array containing items from each in an alternating pattern.
	 * If one array has fewer items, then the remaining items from the other array are appended to the end.
	 *
	 * @param other The other array to zip with.
	 * @return A new array containing items from both.
	 */
	array zip(const array &other) const noexcept;

	/**
	 * @brief Enumerate the array as {index, value} pairs.
	 *
	 * This function should be used when iterating over the array
	 * using range-based for loop syntax. E.g.
	 * ```cpp
	 * array<zstring> arr = {"a", "b", "c"};
	 * for (auto [index, value] = arr.enumerate()) {
	 * 	...
	 * }
	 * ```
	 *
	 * @return An enumeration object for iterating over this array.
	 */
	inline enumeration<T> enumerate() noexcept {
		return enumeration<T>{array_data.data(), length()};
	}

	/**
	 * @brief Enumerate the array as {index, value} pairs.
	 *
	 * This function should be used when iterating over the array
	 * using range-based for loop syntax. E.g.
	 * ```cpp
	 * array<zstring> arr = {"a", "b", "c"};
	 * for (auto [index, value] = arr.enumerate()) {
	 * 	...
	 * }
	 * ```
	 *
	 * @return An enumeration object for iterating over this array.
	 */
	inline enumeration<const T> enumerate() const noexcept {
		return enumeration<const T>{array_data.data(), length()};
	}

	/**
	 * @brief Get pointer to the beginning of the array.
	 *
	 * This member function should not be used directly.
	 * It is meant for C++11's range-based for loop syntax.
	 *
	 * @return A pointer to the first element in the array. 0 if no elements.
	 */
	inline T *begin() const noexcept override {
		return array_data.empty() ? NULL : (T *)&array_data.front();
	}

	/**
	 * @brief Get pointer to the end of the array.
	 *
	 * This member function should not be used directly.
	 * It is meant for C++11's range-based for loop syntax.
	 *
	 * @return A pointer to right after the last element in the array. 0 if no elements.
	 */
	inline T *end() const noexcept override {
		return begin() + array_data.size();
	}

#ifdef __has_include
#if __has_include(<cereal/cereal.hpp>)
	/**
	 * @brief JSON specialization of serialization output.
	 * @param ar The output archive.
	 */
	void save(cereal::JSONOutputArchive &ar) const {
		ar.makeArray();
		for (int i = 0; i < (int)array_data.size(); i++) {
			ar(array_data[i]);
		}
	}

	/**
	 * @brief XML specialization of serialization output.
	 * @param ar The output archive.
	 */
	void save(cereal::XMLOutputArchive &ar) const {
		for (int i = 0; i < (int)array_data.size(); i++) {
			ar(cereal::make_nvp(std::to_string(i), array_data[i]));
		}
	}

	/**
	 * @brief Binary specialization of serialization output.
	 * @param ar The output archive.
	 */
	template <typename archive>
	void save(archive &ar) const {
		ar((size_t)array_data.size());
		for (int i = 0; i < (int)array_data.size(); i++) {
			ar(array_data[i]);
		}
	}

	/**
	 * @brief JSON specialization of serialization input.
	 * @param ar The input archive.
	 */
	void load(cereal::JSONInputArchive &ar) {
		CEREAL_SIZE_TYPE sz;
		ar.loadSize(sz);
		array_data.reserve(sz);

		T data;
		for (int i = 0; i < sz; i++) {
			ar(data);
			array_data.push_back(data);
		}
	}

	/**
	 * @brief XML specialization of serialization input.
	 * @param ar The input archive.
	 */
	void load(cereal::XMLInputArchive &ar) {
		CEREAL_SIZE_TYPE sz;
		ar.loadSize(sz);
		array_data.reserve(sz);

		T data;
		for (CEREAL_SIZE_TYPE i = 0; i < sz; i++) {
			ar(data);
			array_data.push_back(data);
		}
	}

	/**
	 * @brief Binary specialization of serialization input.
	 * @param ar The input archive.
	 */
	template <class archive>
	void load(archive &ar) {
		clear();
		CEREAL_SIZE_TYPE sz;
		ar(sz);
		array_data.reserve(sz);

		T data;
		for (CEREAL_SIZE_TYPE i = 0; i < sz; i++) {
			ar(data);
			array_data.push_back(data);
		}
	}

#endif
#endif
};

template <typename T>
array<T>::array(const array<T> &other) {
	array_data = other.array_data;
}

template <typename T>
array<T>::array(const std::vector<T> &other) {
	array_data = other;
}

template <typename T>
template <typename... Args>
array<T>::array(const T &arg1, const Args &...args) {
	init(arg1, args...);
}

/**
 * @brief Array assignment operator.
 *
 * Clear the contents of this array and create
 * a copy of another array's contents into this one.
 *
 * @param other the array to copy from.
 *
 * @return This array after the operation (for
 * @b a=b=c type expressions).
 */
template <typename T>
array<T> &array<T>::operator=(const array<T> &other) {
	array_data = other.array_data;

	return *this;
}

/**
 * @brief Initializer list assignment operator.
 *
 * Clear the contents of this array and copy the contents
 * of an initializer list into this array.
 *
 * @param other The initializer list to copy from.
 *
 * @return This array after the operation (for
 * @b a=b=c type expressions).
 */
template <typename T>
array<T> &array<T>::operator=(const std::initializer_list<T> &other) {
	array_data.clear();
	array_data.reserve(other.size());
	for (auto &item : other) {
		array_data.push_back(item);
	}

	return *this;
}

/**
 * @brief Check whether two arrays' contents are the same.
 *
 * @param other the array to compare with this one.
 *
 * @return \b True if both arrays contain the same
 * contents in the same order, and the same number of
 * contents. \b False otherwise.
 */
template <typename T>
bool array<T>::operator==(const array<T> &other) const {
	if (array_data.size() != other.array_data.size()) {
		return false;
	}

	for (int i = 0; i < (int)array_data.size(); i++) {
		if (!eq(array_data.at(i), other.array_data.at(i))) {
			return false;
		}
	}

	return true;
}

/**
 * @brief Array greater-than operator
 *
 * @param other the array to compare with this one.
 *
 * @return \b True if the difference between the two arrays'
 * elements add to a positive number, or this array has more
 * elements. \b False otherwise.
 */
template <typename T>
bool array<T>::operator>(const array<T> &other) const {
	if (array_data.size() != other.array_data.size()) {
		return (array_data.size() > other.array_data.size());
	}

	int gt_count = 0;

	for (int i = 0; i < (int)array_data.size(); i++) {
		if (gt(array_data.at(i), other.array_data.at(i))) {
			gt_count++;
		} else if (lt(array_data.at(i), other.array_data.at(i))) {
			gt_count--;
		}
	}

	return gt_count > 0;
}

/**
 * @brief Array less-than operator
 *
 * @param other the array to compare with this one.
 *
 * @return \b True if the difference between the two arrays'
 * elements add to a negative number, or this array has fewer
 * elements. \b False otherwise.
 */
template <typename T>
bool array<T>::operator<(const array &other) const {
	if (array_data.size() != other.array_data.size()) {
		return (array_data.size() < other.array_data.size());
	}

	int gt_count = 0;

	for (int i = 0; i < (int)array_data.size(); i++) {
		if (gt(array_data.at(i), other.array_data.at(i))) {
			gt_count++;
		} else if (lt(array_data.at(i), other.array_data.at(i))) {
			gt_count--;
		}
	}

	return gt_count < 0;
}

/**
 * @brief Check whether two arrays' contents are different.
 *
 * @param other the array to compare with this one.
 *
 * @return \b False if both arrays contain the same
 * contents in the same order, and the same number of
 * contents. \b True otherwise.
 */
template <typename T>
inline bool array<T>::operator!=(const array &other) const {
	return !operator==(other);
}

/**
 * @brief Array greater-than-or-equal operator
 *
 * @param other the array to compare with this one.
 *
 * @return \b False if the difference between the two arrays'
 * elements add to a negative number, or this array has fewer
 * elements. \b True otherwise.
 */
template <typename T>
inline bool array<T>::operator>=(const array &other) const {
	return !operator<(other);
}

/**
 * @brief Array less-than-or-equal operator
 *
 * @param other the array to compare with this one.
 *
 * @return \b False if the difference between the two arrays'
 * elements add to a positive number, or this array has more
 * elements. \b True otherwise.
 */
template <typename T>
inline bool array<T>::operator<=(const array<T> &other) const {
	return !operator>(other);
}

template <typename T>
inline void array<T>::clear() {
	array_data.clear();
}

template <typename T>
array<T> &array<T>::insert(const T &object, int index) {
	// if index is negative, insert from end of the array.
	if (index < 0) {
		index += array_data.size() + 1;
	}

	// keep within bounds of array.
	if (index > (int)array_data.size()) {
		index = array_data.size();
	}
	if (index < 0) {
		index = 0;
	}

	array_data.insert(array_data.begin() + index, object);

	return *this;
}

template <typename T>
array<T> &array<T>::insert(const array &other, int index) {
	// if index is negative, insert from end of the array.
	if (index < 0) {
		index += array_data.size() + 1;
	}

	// keep within bounds of array.
	if (index > (int)array_data.size()) {
		index = array_data.size();
	}
	if (index < 0) {
		index = 0;
	}

	for (const auto &item : other.array_data) {
		array_data.insert(array_data.begin() + index++, item);
	}

	return *this;
}

/**
 * @brief Append an object to the end of the array.
 *
 * Appends the given data to the end of the array.
 *
 * @warning This method ignores any sorting that the current array may have in place!
 * Subsequent searches on sorted arrays may return unpredictable results if used incorrectly.
 *
 * @param object the data to aappend to the array.
 * @see add()
 * @see push()
 */
template <typename T>
void array<T>::append(const T &object) {
	array_data.push_back(object);
}

/**
 * @brief Remove an object from the array.
 *
 * @param index the index of the object to be removed.
 *
 * @return A reference to this array after modification.
 */
template <typename T>
array<T> &array<T>::remove(int index) {
	if (index < 0) {
		index += array_data.size() + 1;
	}
	if ((index >= array_data.size()) || (index < 0)) {
		return *this;
	}

	array_data.erase(array_data.begin() + index);

	return *this;
}

/**
 * @brief Remove all elements in a subset of the array.
 *
 * @param index the index of the first object to be removed.
 * @param count the number of objects to be removed.
 *
 * @return A reference to this array after modification.
 */
template <typename T>
array<T> &array<T>::remove(int index, int count) {
	if (!count) {
		return *this;
	}

	if (index < 0) {
		index += array_data.size() + 1;
	}

	int start, end;

	if (count > 0) {
		start = index;
		end = index + count;
	} else {
		start = index + count + 1;
		end = index + 1;
	}

	if ((end <= 0) || (start >= (int)array_data.size())) {
		return *this;
	}
	if (start < 0) {
		start = 0;
	}
	if (end > (int)array_data.size()) {
		end = array_data.size();
	}

	array_data.erase(array_data.begin() + start, array_data.begin() + end);

	return *this;
}

template <typename T>
size_t array<T>::size() const noexcept {
	size_t bytes = sizeof(*this);
	for (auto &item : array_data) {
		bytes += z::core::size(item);
	}
	return bytes;
}

template <typename T>
int array<T>::length() const noexcept {
	return array_data.size();
}

/**
 * @brief Function to get the object at the given index.
 *
 * Identical behavior to at(int), but allows indexing
 * with square brackets.
 *
 * @param index the index of the desired object.
 * @return The object at the given index.
 * @exception std::out_of_range if index is an invalid index.
 *
 * @see at(int)
 */
template <typename T>
T &array<T>::at(int index) {
	return array_data.at(index);
}

/**
 * @brief Const function to get the object at the given index.
 *
 * Identical behavior to at(int), but allows indexing
 * with square brackets.
 *
 * @param index the index of the desired object.
 * @return The object at the given index.
 * @exception std::out_of_range if index is an invalid index.
 *
 * @see at(int) const
 */
template <typename T>
const T &array<T>::at(int index) const {
	return array_data.at(index);
}

/**
 * @brief Replace all objects in the given range with an object.
 *
 * @param index the index of the first object to replace.
 * @param count the number of objects to replace.
 * @param object the object to insert into the gap.
 *
 * @return A reference to this array after modification.
 *
 * @see replace(int,int,const array&)
 */
template <typename T>
array<T> &array<T>::replace(int index, int count, const T &object) {
	if (!count) {
		return *this;
	}

	if (index < 0) {
		index += array_data.size() + 1;
	}

	int start, end;

	if (count > 0) {
		start = index;
		end = index + count;
	} else {
		start = index + count + 1;
		end = index + 1;
	}

	if ((end <= 0) || (start >= (int)array_data.size())) {
		return *this;
	}
	if (start < 0) {
		start = 0;
	}
	if (end > (int)array_data.size()) {
		end = array_data.size();
	}

	array_data.erase(array_data.begin() + start, array_data.begin() + end);
	array_data.insert(array_data.begin() + start, object);

	return *this;
}

/**
 * @brief Replace all objects in the given range with an array of objects.
 *
 * @param index the index of the first object to replace.
 * @param count the number of objects to replace.
 * @param other the array to copy from.
 *
 * @return A reference to this array after modification.
 *
 * @see replace(int,int,const T&)
 */
template <typename T>
array<T> &array<T>::replace(int index, int count, const array<T> &other) {
	if (index < 0) {
		index += array_data.size();
	}

	int start, end;

	if (count >= 0) {
		start = index;
		end = index + count;
	} else {
		start = index + count + 1;
		end = index + 1;
	}

	if ((end <= 0) || (start >= (int)array_data.size())) {
		return *this;
	}
	if (start < 0) {
		start = 0;
	}
	if (end > (int)array_data.size()) {
		end = array_data.size();
	}

	if (count) {
		array_data.erase(array_data.begin() + start, array_data.begin() + end);
	}
	array_data.insert(array_data.begin() + start, other.array_data.begin(), other.array_data.end());

	return *this;
}

template <typename T>
array<T> array<T>::subset(int index, int count) const {
	array<T> output;

	if (!count) {
		return *this;
	}

	if (index < 0) {
		index += array_data.size() + 1;
	}

	int start, end;

	if (count > 0) {
		start = index;
		end = index + count;
	} else {
		start = index + count + 1;
		end = index + 1;
	}

	if ((end <= 0) || (start >= (int)array_data.size())) {
		return *this;
	}
	if (start < 0) {
		start = 0;
	}
	if (end > (int)array_data.size()) {
		end = array_data.size();
	}

	if (end - start > 0) {
		output.array_data.reserve(end - start);
	}
	for (int i = start; i < end; i++) {
		output.array_data.push_back(array_data[i]);
	}

	return output;
}

template <typename T>
bool array<T>::operator()(const T &arg1, const T &arg2) const {
	return greater(arg1, arg2);
}

template <typename T>
bool array<T>::isValid(int index) const {
	if (index < 0) {
		index += array_data.size();
	}
	return (index < (int)array_data.size()) && (index >= 0);
}

template <typename T>
array<T> &array<T>::swap(int index1, int index2) {
	auto temp = at(index1);
	array_data[index1] = at(index2);
	array_data[index2] = temp;
	return *this;
}

template <typename T>
template <typename U>
array<U> array<T>::map(std::function<U(const T &)> lambda) const {
	array<U> result;
	result.increase(array_data.size());

	for (const auto &i : array_data) {
		result.add(lambda(i));
	}

	return result;
}

template <typename T>
array<T> array<T>::filter(std::function<bool(const T &)> lambda) const {
	array result;
	result.increase(array_data.size()); // Increase it to the max size for performance, but it will likely be smaller than this.

	for (const auto &i : array_data) {
		if (lambda(i)) {
			result.add(i);
		}
	}

	return result;
}

template <typename T>
T array<T>::reduce(std::function<T(const T &, const T &)> lambda, const T &defaultValue) const {
	const auto len = array_data.size();
	if (len == 0) {
		return defaultValue;
	}

	auto result = array_data[0];
	for (int i = 1; i < len; ++i) {
		result = lambda(result, array_data[i]);
	}

	return result;
}

template <typename T>
array<T> array<T>::zip(const array<T> &other) const noexcept {
	array<T> result;
	result.increase(length() + other.length());

	int len = length() < other.length() ? length() : other.length();
	for (int i = 0; i < len; i++) {
		result.push(array_data[i]);
		result.push(other.array_data[i]);
	}
	if (length() < other.length()) {
		for (int i = len; i < length(); i++) {
			result.push(array_data[i]);
		}
	} else {
		for (int i = len; i < other.length(); i++) {
			result.push(other.array_data[i]);
		}
	}

	return result;
}

} // namespace core
} // namespace z

#define zarray z::core::array
