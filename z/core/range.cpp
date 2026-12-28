#include "range.hpp"
#include <iostream>

namespace z {
namespace core {

generator<long, long> range(long begin, long end, long step) noexcept {
	return generator<long, long>(begin, [end, step](long &state) -> std::optional<long> {
		const long index = state;
		state += step;

		if ((step >= 0) ? state > end : state < end) {
			return {};
		}

		return index;
	});
}

generator<long, long> range(long end) noexcept {
	return range(0, end, 1);
}

generator<long, long> range(long begin, const sentinel &check, long step) noexcept {
	return generator<long, long>(begin, [&check, step](long &state) -> std::optional<long> {
		const long index = state;
		state += step;

		if (check(index, step)) {
			return {};
		}

		return index;
	});
}

} // namespace core
} // namespace z
