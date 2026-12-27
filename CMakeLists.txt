cmake_minimum_required(VERSION 3.16)
project(PSM_A1 C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

option(ENABLE_COVERAGE "Enable gcov coverage" OFF)
option(BUILD_GUI "Build the Raylib app" ON)

include(FetchContent)

add_library(egeom STATIC src/math/egeom.c)
target_include_directories(egeom PUBLIC src/math)
if(UNIX)
    target_link_libraries(egeom PUBLIC m)
endif()

add_library(eservices STATIC src/services/euclid_graph.c)
target_include_directories(eservices PUBLIC src/services)
target_link_libraries(eservices PUBLIC egeom)

if(ENABLE_COVERAGE)
    target_compile_options(egeom PRIVATE --coverage -O0 -g)
    target_link_options(egeom PUBLIC --coverage)
    target_compile_options(eservices PRIVATE --coverage -O0 -g)
    target_link_options(eservices PUBLIC --coverage)
endif()

if(BUILD_GUI)
    find_package(raylib QUIET)
    if(NOT raylib_FOUND)
        FetchContent_Declare(
                raylib
                GIT_REPOSITORY https://github.com/raysan5/raylib.git
                GIT_TAG 5.5
                GIT_SHALLOW TRUE
        )
        set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(raylib)
    endif()

    add_executable(PSM_A1 src/main.c src/gui/gui.c)
    target_include_directories(PSM_A1 PRIVATE src/gui)
    target_link_libraries(PSM_A1 PRIVATE eservices raylib)
endif()

FetchContent_Declare(
        unity
        GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
        GIT_TAG v2.6.0
        GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(unity)

enable_testing()
add_executable(test_math tests/test_math.c)
target_link_libraries(test_math PRIVATE egeom unity)
add_test(NAME math_tests COMMAND test_math)

add_executable(test_services tests/test_services.c)
target_link_libraries(test_services PRIVATE eservices unity)
add_test(NAME services_tests COMMAND test_services)