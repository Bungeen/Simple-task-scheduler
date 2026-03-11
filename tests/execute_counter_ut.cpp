#include <scheduler.h>

#include <string>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

TEST(ExecuteCounter, MultiplyGet) {
    TTaskScheduler scheduler;
    int k = 0;
    auto id1 = scheduler.add([&k](float a, float c) {++k; return a * c;}, 10.0f, 20.0f);

    EXPECT_TRUE(scheduler.getResult<float>(id1) == 200);
    EXPECT_TRUE(scheduler.getResult<float>(id1) == 200);
    EXPECT_TRUE(scheduler.getResult<float>(id1) == 200);

    EXPECT_TRUE(k == 1);
}


TEST(ExecuteCounter, GetAndExecuteAll) {
    TTaskScheduler scheduler;
    int k = 0;
    auto id1 = scheduler.add([&k](float a, float c) {++k; return a * c;}, 10.0f, 20.0f);
    auto id2 = scheduler.add([&k]() {++k; return std::string("aba");});

    scheduler.executeAll();

    EXPECT_TRUE(scheduler.getResult<float>(id1) == 200);
    EXPECT_TRUE(scheduler.getResult<float>(id1) == 200);
    EXPECT_TRUE(scheduler.getResult<std::string>(id2) == "aba");

    EXPECT_TRUE(k == 2);
}


TEST(ExecuteCounter, MultiplyExecuteAll) {
    TTaskScheduler scheduler;
    int k = 0;
    auto id1 = scheduler.add([&k](float a, float c) {++k; return a * c;}, 10.0f, 20.0f);
    auto id2 = scheduler.add([&k]() {++k; return std::string("aba");});
    auto id3 = scheduler.add([&k](int a) {++k; return a * a * -1;}, 40);

    scheduler.executeAll();
    scheduler.executeAll();
    scheduler.executeAll();

    EXPECT_TRUE(scheduler.getResult<float>(id1) == 200);
    EXPECT_TRUE(scheduler.getResult<int>(id3) == -1600);
    EXPECT_TRUE(scheduler.getResult<std::string>(id2) == "aba");

    EXPECT_TRUE(k == 3);
}


TEST(ExecuteCounter, LinkedTaskCounter) {
    TTaskScheduler scheduler;
    int k = 0;
    auto id1 = scheduler.add([&k](float a, float c) {++k; return a * c;}, 10.0f, 20.0f);
    auto id2 = scheduler.add([&k](float c, int p) {++k; return c + p;}, scheduler.getFutureResult<float>(id1), 50);
    auto id3 = scheduler.add([&k](float a) {++k; return a * -1;}, scheduler.getFutureResult<float>(id2));

    scheduler.executeAll();
    scheduler.executeAll();
    scheduler.executeAll();

    EXPECT_TRUE(scheduler.getResult<float>(id1) == 200);
    EXPECT_TRUE(scheduler.getResult<float>(id3) == -250);
    EXPECT_TRUE(scheduler.getResult<float>(id2) == 250);

    EXPECT_TRUE(k == 3);
}


TEST(ExecuteCounter, LinkedTaskCounterLastExecuted) {
    TTaskScheduler scheduler;
    int k = 0;
    auto id1 = scheduler.add([&k](float a, float c) {++k; return a * c;}, 10.0f, 20.0f);
    auto id2 = scheduler.add([&k](float c, int p) {++k; return c + p;}, scheduler.getFutureResult<float>(id1), 50);
    auto id3 = scheduler.add([&k](float a) {++k; return a * -1;}, scheduler.getFutureResult<float>(id2));

    EXPECT_TRUE(scheduler.getResult<float>(id3) == -250);

    EXPECT_TRUE(scheduler.getResult<float>(id3) == -250);

    EXPECT_TRUE(k == 3);
}