#include "../../z/all.hpp"
#include "catch/catch_amalgamated.hpp"

using z::core::equals;
using z::core::greater;
using z::core::lesser;

struct OrderedValue {
	int value;

	bool operator==(const OrderedValue &other) const noexcept {
		return value == other.value;
	}

	bool operator<(const OrderedValue &other) const noexcept {
		return value < other.value;
	}

	bool operator>(const OrderedValue &other) const noexcept {
		return value > other.value;
	}
};

struct RawValue {
	std::uint8_t first;
	std::uint8_t second;
};

TEST_CASE("Compare values with native operators", "[compare]") {
	OrderedValue a{1};
	OrderedValue b{2};
	OrderedValue c{1};

	REQUIRE(equals(a, a) == true);
	REQUIRE(equals(a, b) == false);
	REQUIRE(equals(a, c) == true);

	REQUIRE(greater(b, a) == true);
	REQUIRE(greater(a, b) == false);
	REQUIRE(greater(a, c) == false);

	REQUIRE(lesser(a, b) == true);
	REQUIRE(lesser(b, a) == false);
	REQUIRE(lesser(a, c) == false);
}

TEST_CASE("Compare raw POD values via memcmp fallback", "[compare]") {
	RawValue a{1, 0};
	RawValue b{2, 0};
	RawValue c{1, 0};

	REQUIRE(equals(a, a) == true);
	REQUIRE(equals(a, b) == false);
	REQUIRE(equals(a, c) == true);

	REQUIRE(greater(b, a) == true);
	REQUIRE(greater(a, b) == false);
	REQUIRE(greater(a, c) == false);

	REQUIRE(lesser(a, b) == true);
	REQUIRE(lesser(b, a) == false);
	REQUIRE(lesser(a, c) == false);
}

TEST_CASE("Compare various class instances", "[compare]") {
	zstring str = "abc";
	REQUIRE(equals(str, "abc"_zs));
	REQUIRE(greater(str, "abb"_zs));
	REQUIRE(lesser(str, "abd"_zs));
}
