#include <scheduler.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

TEST(PossibleCycles, SimpleCycle) {
    TTaskScheduler scheduler_first;

    TTaskScheduler scheduler_second;
    
    auto id1_1 = scheduler_first.add([&scheduler_first](float a) {scheduler_first.executeAll(); return a;}, 10.0f);

    ASSERT_THROW(scheduler_first.executeAll(), std::runtime_error);
}


TEST(PossibleCycles, AdvanceCycle) {
    TTaskScheduler scheduler_first;

    TTaskScheduler scheduler_second;
    
    auto id1_1 = scheduler_first.add([&scheduler_second](float a) {scheduler_second.executeAll(); return a;}, 10.0f);
    auto id1_2 = scheduler_second.add([&scheduler_first](float a) {scheduler_first.executeAll(); return a;}, 10.0f);

    ASSERT_THROW(scheduler_first.executeAll(), std::runtime_error);
}