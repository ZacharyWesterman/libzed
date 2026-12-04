#include "stringIterator.hpp"
#include "charFunctions.hpp"
#include <iostream>

namespace z {
namespace core {

template <>
stringIterator<utf32> stringIterator<utf32>::operator++() noexcept {
	offset += 4;
	return *this;
}

template <>
stringIterator<utf16> stringIterator<utf16>::operator++() noexcept {
	offset += 2;
	return *this;
}

template <>
stringIterator<utf8> stringIterator<utf8>::operator++() noexcept {
	auto ct = lenFromUTF8(&data[offset]);
	offset += ct ? ct : 1;
	if (offset > len) {
		offset = len;
	}
	return *this;
}

template <>
stringIterator<ascii> stringIterator<ascii>::operator++() noexcept {
	offset++;
	return *this;
}

template <>
uint32_t stringIterator<utf32>::operator*() const noexcept {
	uint32_t *chr = (uint32_t *)&data[offset];
	return *chr;
}

template <>
uint32_t stringIterator<utf16>::operator*() const noexcept {
	uint16_t *chr = (uint16_t *)&data[offset];
	return *chr;
}

template <>
uint32_t stringIterator<utf8>::operator*() const noexcept {
	return fromUTF8(&data[offset]);
}

template <>
uint32_t stringIterator<ascii>::operator*() const noexcept {
	return data[offset];
}

} // namespace core
} // namespace z
