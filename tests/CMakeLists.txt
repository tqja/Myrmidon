include(FetchContent)
FetchContent_Declare(
googletest
GIT_REPOSITORY https://github.com/google/googletest.git
GIT_TAG v1.18.0
)
FetchContent_MakeAvailable(googletest)

add_executable(myrmidon_test perft_test.cpp search_test.cpp test_env.cpp)
target_link_libraries(myrmidon_test PRIVATE myrmidon_engine GTest::gtest GTest::gtest_main)
add_test(NAME myrmidon_test COMMAND myrmidon_test)