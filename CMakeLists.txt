cmake_minimum_required(VERSION 3.14)
project(VendingMachine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# GoogleTest
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Include directories
include_directories(include)

# Source files
file(GLOB SOURCES "src/*.cpp")
# Exclude main.cpp from tests library if we were making one, but for now let's just keep sources together
# Better approach: Create a library for the core logic to link against both main app and tests

add_library(core_lib
    src/Product.cpp
    src/Inventory.cpp
    src/VendingMachine.cpp
    src/AdminInterface.cpp
    src/Utils.cpp
)

# Main Executable
add_executable(VendingMachineApp src/main.cpp)
target_link_libraries(VendingMachineApp PRIVATE core_lib)

# Tests
enable_testing()
add_subdirectory(tests)
