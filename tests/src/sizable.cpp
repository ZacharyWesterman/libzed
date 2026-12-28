#include "../../z/all.hpp"
#include "catch/catch_amalgamated.hpp"

using z::core::sizable;

class test_class : public sizable<test_class> {
public:
	size_t size() const noexcept {
		return 123;
	}
};

TEST_CASE("Sizable interface tests", "[sizable]") {
	REQUIRE(test_class{}.size() == 123);
	REQUIRE(z::core::size(test_class{}) == 123);
	REQUIRE(z::core::size(int{}) == sizeof(int{}));

	REQUIRE(z::core::size(zstring8{}) == 1 + sizeof(zstring8));
	REQUIRE(z::core::size(zstringa{}) == 1 + sizeof(zstringa));
	REQUIRE(z::core::size(zstring16{}) == 2 + sizeof(zstring16));
	REQUIRE(z::core::size(zstring32{}) == 4 + sizeof(zstring32));

	zarray<zstring> list;
	REQUIRE(z::core::size(list) == sizeof(list));
	zstring child1 = "testval";
	list.push(child1);
	REQUIRE(z::core::size(list) == sizeof(list) + z::core::size(child1));

	zarray<z::util::generic> glist;
	z::util::generic gitem = 1;
	REQUIRE(z::core::size(glist) == sizeof(glist));
	REQUIRE(z::core::size(gitem) == sizeof(z::util::generic));
	glist.push(gitem);
	REQUIRE(z::core::size(glist) == sizeof(glist) + sizeof(z::util::generic));
}
