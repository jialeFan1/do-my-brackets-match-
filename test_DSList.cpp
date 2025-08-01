#define CATCH_CONFIG_MAIN
#include "catch2/catch.hpp"
#include "DSList.h"
// add includes


TEST_CASE("Check that DSList works", "[DSList]")
{
   DSList<int> list1;

    SECTION("push_front and size")
    {
        list1.push_front(1);
        REQUIRE(list1.size() == 1);

        list1.push_front(2);
        REQUIRE(list1.size() == 2);

        list1.push_front(3);
        REQUIRE(list1.size() == 3);
    }

    SECTION("push_back and size")
    {
        list1.push_back(1);
        REQUIRE(list1.size() == 1);

        list1.push_back(2);
        REQUIRE(list1.size() == 2);

        list1.push_back(3);
        REQUIRE(list1.size() == 3);
    }

    SECTION("pop_front")
    {
        list1.push_front(1);
        list1.push_front(2);
        list1.push_front(3);

        list1.pop_front();
        REQUIRE(list1.size() == 2);
        REQUIRE(list1.find(3) == -1);
        REQUIRE(list1.find(2) == 0);
        REQUIRE(list1.find(1) == 1);

        list1.pop_front();
        REQUIRE(list1.size() == 1);
        REQUIRE(list1.find(2) == -1);
        REQUIRE(list1.find(1) == 0);

        list1.pop_front();
        REQUIRE(list1.size() == 0);
        REQUIRE(list1.find(1) == -1);
    }

    SECTION("pop_back")
    {
        list1.push_front(1);
        list1.push_front(2);
        list1.push_front(3);

        list1.pop_back();
        REQUIRE(list1.size() == 2);
        REQUIRE(list1.find(1) == -1);
        REQUIRE(list1.find(2) == 1);
        REQUIRE(list1.find(3) == 0);

        list1.pop_back();
        REQUIRE(list1.size() == 1);
        REQUIRE(list1.find(3) == 0);
        REQUIRE(list1.find(2) == -1);

        list1.pop_back();
        REQUIRE(list1.size() == 0);
        REQUIRE(list1.find(2) == -1);
    }

    SECTION("delete_first")
    {
        list1.push_front(1);
        list1.push_front(2);
        list1.push_front(3);
        list1.push_front(2);

        list1.delete_first(2);
        REQUIRE(list1.size() == 3);
        REQUIRE(list1.find(2) == 1);

        list1.delete_first(3);
        REQUIRE(list1.size() == 2);
        REQUIRE(list1.find(3) == -1);
        REQUIRE(list1.find(2) == 0);
        REQUIRE(list1.find(1) == 1);

        list1.delete_first(4);
        REQUIRE(list1.size() == 2);
        REQUIRE(list1.find(1) == 1);
        REQUIRE(list1.find(2) == 0);
    }
}

// you can run the test using Run CTest in the task bar or by running the tests executable. 