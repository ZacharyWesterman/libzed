#include "executable.hpp"

#if defined(_WIN32)
#include <windows.h>
#elif defined(__linux__) || defined(__wasm__)
#include <unistd.h>
#define _getcwd getcwd
#else
#warning file::dir is incompatible with target OS! Please create a pull request or open an issue on GitHub.
#endif

namespace z {
namespace file {
zpath executable() noexcept {
	char buf[FILENAME_MAX + 1];
#if defined(_WIN32)
	long length = GetModuleFileNameA(nullptr, buf, FILENAME_MAX);
#elif defined(__linux__) || defined(__wasm__)
	size_t length = readlink("/proc/self/exe", buf, FILENAME_MAX);
#endif
	buf[length] = '\0';
	return buf;
}
} // namespace file
} // namespace z
