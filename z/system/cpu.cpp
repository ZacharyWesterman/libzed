#include "cpu.hpp"

#if !defined(__arm__) && !defined(__aarch64__) && !defined(__wasm__)
#include <cpuid.h>
#endif
#include <thread>

namespace z::system::cpu {

zstring vendor() noexcept {
#if defined(__wasm__)
	return "WASM";
#elif defined(__arm__) || defined(__aarch64__)
	return "ARM";
#else
	// ECX is set to zero for CPUID function 4.
	uint32_t eax(0), ebx(0), ecx(0), edx(0);
	if (!__get_cpuid(0, &eax, &ebx, &ecx, &edx)) {
		return ""; // Unable to determine vendor
	}

	char vendor[13];
	vendor[12] = 0;

	uint32_t *ptr = (uint32_t *)vendor;

	ptr[0] = ebx;
	ptr[1] = edx;
	ptr[2] = ecx;

	return vendor;
#endif
}

int count() noexcept {
	auto cpu_ct = std::thread::hardware_concurrency();
	if (cpu_ct < 1) {
		cpu_ct = 1;
	}
	return cpu_ct;
}

} // namespace z::system::cpu
