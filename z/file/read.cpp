#include "read.hpp"
#include "exceptions.hpp"

namespace z {
namespace file {

zstring read(const zpath &filename) {
	std::ifstream file(filename.cstring(), std::ios::binary);

	if (!file) {
		throw unreadable(filename);
	}

	return zstring().readall(file);
}

} // namespace file
} // namespace z
