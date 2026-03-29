file(GLOB_RECURSE TEST_SOURCES ${CMAKE_SOURCE_DIR}/src/*.cpp)
list(FILTER TEST_SOURCES EXCLUDE REGEX ".main\\.cpp$")

include(GoogleTest)

# Core tests
add_executable(core_map Core/MapTests.cpp ${TEST_SOURCES})
target_link_libraries(core_map PRIVATE GTest::gtest_main)
target_include_directories(core_map PRIVATE ${CMAKE_SOURCE_DIR}/src)
gtest_discover_tests(core_map PROPERTIES LABELS Core)

add_executable(core_unit Core/UnitTests.cpp ${TEST_SOURCES})
target_link_libraries(core_unit PRIVATE GTest::gtest_main)
target_include_directories(core_unit PRIVATE ${CMAKE_SOURCE_DIR}/src)
gtest_discover_tests(core_unit PROPERTIES LABELS Core)

# Group tests
add_custom_target(tests_core DEPENDS core_map core_unit)

add_custom_target(tests_all DEPENDS tests_core)
