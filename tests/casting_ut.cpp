#include <scheduler.h>

#include <string>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

TEST(Casting, SimpleCast) {
    TTaskScheduler scheduler;

    float a = 12.5f;
    float b = 8.5f;
    auto id1 = scheduler.add([](float a, float b) {return a * b;}, a, b);
    auto id2 = scheduler.add([]() {return true;});

    scheduler.executeAll();

    EXPECT_TRUE(scheduler.getResult<float>(id1) == 106.25f);
    EXPECT_TRUE(scheduler.getResult<int>(id1) == 106);

    EXPECT_TRUE(scheduler.getResult<int>(id2) == 1);
}


TEST(Casting, ComplexCast) {
    TTaskScheduler scheduler;

    float a = 12.5f;
    float b = 8.5f;
    auto id1 = scheduler.add([](float a, float b) {return a * b;}, a, b);
    auto id2 = scheduler.add([](int a, std::string b) {return a + b.size();}, scheduler.getFutureResult<int>(id1), "abcd");

    EXPECT_TRUE(scheduler.getResult<int>(id2) == 110);

    EXPECT_TRUE(scheduler.getResult<float>(id1) == 106.25f);
    EXPECT_TRUE(scheduler.getResult<int>(id1) == 106);
}