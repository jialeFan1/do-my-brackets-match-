#define CATCH_CONFIG_MAIN
#include "catch2/catch.hpp"
#include "DSStack.h"

// add includes
TEST_CASE("Empty stack is correctly reported", "[DSStack]")
{
    DSStack<int> stack;
    REQUIRE(stack.empty());
    REQUIRE(stack.size() == 0);
}

TEST_CASE("Pushing and popping elements works as expected", "[DSStack]")
{
    DSStack<int> stack;

    stack.push(5);
    stack.push(10);
    stack.push(15);

    REQUIRE(stack.size() == 3);

    stack.pop();
    REQUIRE(stack.size() == 2);
    REQUIRE(stack.top() == 10);

    stack.pop();
    REQUIRE(stack.size() == 1);
    REQUIRE(stack.top() == 5);

    stack.pop();
    REQUIRE(stack.empty());
}

