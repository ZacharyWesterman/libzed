#include "catch/catch_amalgamated.hpp"

#include "../../z/all.hpp"

using z::file::listFiles;

TEST_CASE("Iteration over files", "[file]") {
	auto gen = z::file::listFiles(z::file::execdir() + "/../data");

	for (const auto &i : gen) {
		(void)i;
	}
}
