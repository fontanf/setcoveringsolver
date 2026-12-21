add_executable(SetCoveringSolver_reduction_test)
target_sources(SetCoveringSolver_reduction_test PRIVATE
    reduction_test.cpp)
# SetCoveringSolver_greedy must come after SetCoveringSolver_set_covering
# since the reduction calls the greedy algorithm.
target_link_libraries(SetCoveringSolver_reduction_test
    SetCoveringSolver_set_covering
    SetCoveringSolver_greedy
    Boost::filesystem
    GTest::gtest_main)
gtest_discover_tests(SetCoveringSolver_reduction_test
    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR})
