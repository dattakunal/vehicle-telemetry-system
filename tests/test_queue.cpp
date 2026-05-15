#include <gtest/gtest.h>
#include <thread>
#include "ThreadSafeQueue.hpp"

TEST(ThreadSafeQueueTest, FIFOOrder)
{
    ThreadSafeQueue<int> q;

    q.push(1);
    q.push(2);
    q.push(3);

    EXPECT_EQ(q.wait_and_pop(), 1);
    EXPECT_EQ(q.wait_and_pop(), 2);
    EXPECT_EQ(q.wait_and_pop(), 3);
}

TEST(ThreadSafeQueueTest, SingleThreadBasic)
{
    ThreadSafeQueue<int> q;

    q.push(42);

    EXPECT_FALSE(q.empty());

    auto value = q.wait_and_pop();
    EXPECT_EQ(value, 42);

    EXPECT_TRUE(q.empty());
}

TEST(ThreadSafeQueueTest, MultiThreadProducerConsumer)
{
    ThreadSafeQueue<int> q;

    std::thread producer([&]()
                         {
        for (int i = 0; i < 100; i++)
            q.push(i); });

    std::thread consumer([&]()
                         {
        for (int i = 0; i < 100; i++)
        {
            auto value = q.wait_and_pop();
            EXPECT_EQ(value, i);
        } });

    producer.join();
    consumer.join();
}