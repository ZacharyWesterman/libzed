#include "../../z/all.hpp"
#include "catch/catch_amalgamated.hpp"

#include <exception>

using z::core::iterable;

class test_iterable : public iterable<test_iterable, const int *> {
private:
	int values[3] = {1, 2, 3};

public:
	const int *begin() const noexcept {
		return values;
	}

	const int *end() const noexcept {
		return values + 3;
	}
};

TEST_CASE("Iterable interface tests", "[iterable]") {
	test_iterable test;

	REQUIRE(*test.begin() == 1);
	REQUIRE(test.end() - test.begin() == 3);

	z::core::iterable<test_iterable, const int *> *iter = (z::core::iterable<test_iterable, const int *> *)&test;

	REQUIRE(test.begin() == iter->begin());

	int sum = 0;
	for (int value : test) {
		sum += value;
	}
	REQUIRE(sum == 6);
}
