#include "split.hpp"

namespace z {
namespace core {

#define SPECIALIZE(E) \
	template <> \
	array<string<E>> split(const string<E> &input, const string<E> &delim) noexcept { \
		array<string<E>> list; \
		int beg = 0; \
		int len = delim.length(); \
		if (!len) { \
			for (auto i : input) { \
				list.add(string<E>(i)); \
			} \
			return list; \
		} \
		int end = input.findAfter(delim, beg); \
		while (end >= 0) { \
			list.add(input.substr(beg, end - beg)); \
			beg = end + len; \
			end = input.findAfter(delim, beg); \
		} \
		list.add(input.substr(beg, input.length() - beg)); \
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
