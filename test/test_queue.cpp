#include <gtest/gtest.h>

#include "../include/queue.h"

TEST(Queue, minimumIsAvailableAfterEveryPush) {
    Queue<int> queue(5);
    queue.push(4);
    EXPECT_EQ(queue.min(), 4);
    queue.push(2);
    EXPECT_EQ(queue.min(), 2);
    queue.push(3);
    EXPECT_EQ(queue.min(), 2);
}

TEST(Queue, minimumUpdatesWhenFrontIsRemoved) {
    Queue<int> queue(5);
    queue.push(1);
    queue.push(3);
    queue.push(2);

    queue.pop();
    EXPECT_EQ(queue.min(), 2);
    queue.pop();
    EXPECT_EQ(queue.min(), 2);
}

TEST(Queue, minimumWorksAcrossBothStacks) {
    Queue<int> queue(6);
    queue.push(5);
    queue.push(1);
    queue.push(4);
    queue.pop(); // Transfer the elements to the outgoing stack.
    queue.push(0); // Keep values in both stacks.

    EXPECT_EQ(queue.min(), 0);
    queue.pop();
    EXPECT_EQ(queue.min(), 0);
    queue.pop();
    EXPECT_EQ(queue.min(), 0);
}

TEST(Queue, duplicateMinimumSurvivesRemoval) {
    Queue<int> queue(4);
    queue.push(2);
    queue.push(2);
    queue.push(3);

    queue.pop();
    EXPECT_EQ(queue.min(), 2);
}

TEST(Queue, minThrowsWhenEmpty) {
    Queue<int> queue(2);
    EXPECT_THROW(queue.min(), std::out_of_range);
}

TEST(Queue, boundedQueueReportsOverflowAndZeroCapacity) {
    Queue<int> queue(1);
    queue.push(7);
    EXPECT_THROW(queue.push(8), std::overflow_error);

    Queue<int> zeroCapacity(0);
    EXPECT_TRUE(zeroCapacity.isFull());
    EXPECT_THROW(zeroCapacity.push(1), std::overflow_error);
}

TEST(Queue, firstLastAndSwapKeepQueueOrder) {
    Queue<int> first(4);
    first.push(3);
    first.push(1);
    first.push(2);
    first.pop();

    Queue<int> second(1);
    second.push(9);
    first.swap(second);

    EXPECT_EQ(first.first(), 9);
    EXPECT_EQ(first.last(), 9);
    EXPECT_EQ(first.min(), 9);
    EXPECT_EQ(second.first(), 1);
    EXPECT_EQ(second.last(), 2);
    EXPECT_EQ(second.min(), 1);
}
