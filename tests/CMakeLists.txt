include(GoogleTest)

add_executable(unit_tests
    test_utils.cpp
    test_product.cpp
    test_inventory.cpp
)

target_link_libraries(unit_tests PRIVATE core_lib gtest_main)

gtest_discover_tests(unit_tests)
