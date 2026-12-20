#include "ext.hpp"
#include "exceptions.hpp"

namespace z::file {

zpath ext(const zpath &path) noexcept {
	auto dot = path.findLast(".");
	return dot < 0 ? "" : path.substr(dot);
}

} // namespace z::file
