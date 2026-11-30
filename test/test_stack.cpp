#include <gtest/gtest.h>

#include "../include/stack.h"

TEST(Stack, pushTopAndPopWork) {
    Stack<int> stack;
    stack.push(10);
    stack.push(20);

    ASSERT_EQ(stack.size(), 2);
    EXPECT_EQ(stack.top(), 20);
    stack.pop();
    EXPECT_EQ(stack.top(), 10);
}

TEST(Stack, popAndTopThrowWhenEmpty) {
    Stack<int> stack;
    EXPECT_THROW(stack.pop(), std::out_of_range);
    EXPECT_THROW(stack.top(), std::out_of_range);
}

TEST(Stack, comparisonUsesElements) {
    Stack<int> first;
    Stack<int> second;
    first.push(1);
    second.push(2);

    EXPECT_LT(first, second);
    EXPECT_NE(first, second);
}
