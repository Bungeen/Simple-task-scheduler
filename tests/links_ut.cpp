#include <scheduler.h>

#include <string>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

TEST(Links, SimpleLink) {
    TTaskScheduler scheduler;
    int k = 0;

    int link_value = 20;
    auto id1 = scheduler.add([](int a, int c) {a -= 5; return a * c;}, link_value, 40);
    link_value = 10;

    EXPECT_TRUE(scheduler.getResult<int>(id1) == 600);
    EXPECT_TRUE(scheduler.getResult<int>(id1) == 600);

    EXPECT_TRUE(link_value == 10);
}

TEST(Links, SimpleLinkSecond) {
    TTaskScheduler scheduler;
    int k = 0;

    int link_value = 20;
    auto id1 = scheduler.add([](int a) {a -= 5; return a;}, link_value);
    link_value = 10;

    EXPECT_TRUE(scheduler.getResult<int>(id1) == 15);
    EXPECT_TRUE(scheduler.getResult<int>(id1) == 15);

    EXPECT_TRUE(link_value == 10);
}

TEST(Links, SimpleLinkThird) {
    TTaskScheduler scheduler;
    int k = 0;

    int link_value = 20;
    auto id1 = scheduler.add([](int a, int c) {c -= 5; return a * c;}, 40, link_value);
    link_value = 10;

    EXPECT_TRUE(scheduler.getResult<int>(id1) == 600);
    EXPECT_TRUE(scheduler.getResult<int>(id1) == 600);

    EXPECT_TRUE(link_value == 10);
}


TEST(Links, SimplePointer) {
    TTaskScheduler scheduler;
    int k = 0;

    int link_value = 20;
    auto id1 = scheduler.add([](int* a, int c) {*a -= 5; return *a * c;}, &link_value, 40);

    EXPECT_TRUE(scheduler.getResult<int>(id1) == 600);
    EXPECT_TRUE(scheduler.getResult<int>(id1) == 600);

    EXPECT_TRUE(link_value == 15);
}


TEST(Links, ComplexPointer) {
    TTaskScheduler scheduler;
    int k = 0;

    int link_value = 20;
    auto id1 = scheduler.add([](int* a, int c) {*a -= 5; return *a * c;}, &link_value, 40);
    auto id2 = scheduler.add([](int* a, int c) {*a -= 5; return *a * c;}, &link_value, scheduler.getFutureResult<int>(id1));

    EXPECT_TRUE(scheduler.getResult<int>(id1) == 600);
    EXPECT_TRUE(scheduler.getResult<int>(id2) == 6000);

    EXPECT_TRUE(link_value == 10);
}


TEST(Links, LinksRemover) {
    TTaskScheduler scheduler;
    int k = 0;

    int link_value = 20;
    auto id1 = scheduler.add([](int& a, int c) {a -= 5; return a * c;}, link_value, 40);
    auto id2 = scheduler.add([](int& a, int c) {a -= 5; return a * c;}, link_value, scheduler.getFutureResult<int>(id1));

    EXPECT_TRUE(scheduler.getResult<int>(id1) == 600);
    EXPECT_TRUE(scheduler.getResult<int>(id2) == 9000);

    EXPECT_TRUE(link_value == 20);
}


TEST(Links, SimpleArray) {
    TTaskScheduler scheduler;
    
    int base[5](1, 2, 3, 4, 5);

    auto id1 = scheduler.add([](int a[], int c) {return a[0] * a[1] + c;}, base, 40);
    auto id2 = scheduler.add([](int a[], int c) {return a[1] * c;}, base, scheduler.getFutureResult<int>(id1));

    EXPECT_TRUE(scheduler.getResult<int>(id1) == 42);
    EXPECT_TRUE(scheduler.getResult<int>(id2) == 84);
}


TEST(Links, SimpleArrayPointer) {
    TTaskScheduler scheduler;
    
    int base[5](1, 2, 3, 4, 5);

    int* p_base = base;

    auto id1 = scheduler.add([](int* a, int c) {return a[0] * a[1] + c;}, p_base, 40);
    auto id2 = scheduler.add([](int* a, int c) {return a[1] * c;}, p_base, scheduler.getFutureResult<int>(id1));

    EXPECT_TRUE(scheduler.getResult<int>(id1) == 42);
    EXPECT_TRUE(scheduler.getResult<int>(id2) == 84);
}


TEST(Links, ConstSimpleArray) {
    TTaskScheduler scheduler;
    
    const int base[5](1, 2, 3, 4, 5);

    auto id1 = scheduler.add([](const int a[], int c) {return a[0] * a[1] + c;}, base, 40);
    auto id2 = scheduler.add([](const int a[], int c) {return a[1] * c;}, base, scheduler.getFutureResult<int>(id1));

    EXPECT_TRUE(scheduler.getResult<int>(id1) == 42);
    EXPECT_TRUE(scheduler.getResult<int>(id2) == 84);
}

TEST(Links, ConstChars) {
    TTaskScheduler scheduler;

    auto id1 = scheduler.add([](std::string a, int c) {return a.size() + c;}, "abcd", 40);
    auto id2 = scheduler.add([](std::string a, int c) {return a.size() * c;}, "abcd", scheduler.getFutureResult<int>(id1));

    EXPECT_TRUE(scheduler.getResult<int>(id1) == 44);
    EXPECT_TRUE(scheduler.getResult<int>(id2) == 176);
}

