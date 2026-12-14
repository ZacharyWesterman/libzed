#include <iostream>
#include <z/system/cpu.hpp>

namespace cpu = z::system::cpu;

int main() {
	("CPU vendor:    "_zs + cpu::vendor()).writeln(std::cout);
	("Logical cores: "_zs + cpu::count()).writeln(std::cout);

	return 0;
}
