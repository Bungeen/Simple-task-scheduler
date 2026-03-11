include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG release-1.12.1
)

# Prevent overriding the parent project's compiler/linker
# settings on Windows
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(
    scheduler-lib-tests
    execute_counter_ut.cpp
    links_ut.cpp
    possible_cycle.cpp
    casting_ut.cpp
)

target_link_libraries(
    scheduler-lib-tests
    GTest::gtest_main
    GTest::gmock_main
)

target_include_directories(scheduler-lib-tests PUBLIC ${PROJECT_SOURCE_DIR})

include(GoogleTest)

gtest_discover_tests(scheduler-lib-tests)
