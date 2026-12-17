#include "split.hpp"

namespace z {
namespace core {

#define SPECIALIZE(E) \
	template <> \
	array<string<E>> split(const string<E> &input, const string<E> &delim) noexcept { \
		array<string<E>> list; \
		if (!delim.length()) { \
			for (auto i : input) { \
				list.add(string<E>(i)); \
			} \
			return list; \
		} \
		int last_ix = 0; \
		int next_ix = input.find(delim); \
		while (next_ix > -1) { \
			list.add(input.substr(last_ix, next_ix - last_ix)); \
			last_ix = next_ix + 1; \
			next_ix = input.findAfter(delim, next_ix + 1); \
		} \
		list.add(input.substr(last_ix, input.length() - last_ix)); \
		return list; \
	} \
\
	template <> \
	array<string<E>> split(const string<E> &input, unsigned int count) noexcept { \
		array<string<E>> list; \
		const int len = input.length(); \
		if (!count) { \
			return list; \
		} \
		if (!len) { \
			list.add(input); \
			return list; \
		} \
		for (int i = 0; i < len; i += count) { \
			list.add(input.substr(i, count)); \
		} \
		return list; \
	}

SPECIALIZE(ascii)
SPECIALIZE(utf8)
SPECIALIZE(utf16)
SPECIALIZE(utf32)

} // namespace core
} // namespace z
