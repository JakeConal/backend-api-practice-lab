cmake_minimum_required(VERSION 3.25)
project(scaffold CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Crow CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

add_library(scaffold_lib
    src/services/example_service.cpp
    src/controllers/example_controller.cpp
    src/controllers/health_controller.cpp
)
target_include_directories(scaffold_lib PUBLIC include)
target_link_libraries(scaffold_lib PUBLIC Crow::Crow nlohmann_json::nlohmann_json)

add_executable(app src/main.cpp)
target_link_libraries(app PRIVATE scaffold_lib)

enable_testing()
find_package(Catch2 3 CONFIG REQUIRED)
add_executable(scaffold_tests
    tests/example_service_test.cpp
)
target_link_libraries(scaffold_tests PRIVATE scaffold_lib Catch2::Catch2WithMain)

include(CTest)
include(Catch)
catch_discover_tests(scaffold_tests)
