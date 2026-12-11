cmake_minimum_required(VERSION 3.10)
project(PCSC CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.15.2
)
# Prevent overriding parent compiler/linker flags on Windows
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(run_tests
        test_main.cpp
        lib/Point.cpp lib/Grid.cpp lib/Functions.cpp lib/Integration.cpp lib/File.cpp)
target_link_libraries(run_tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(run_tests)
add_executable(main_code code.cpp lib/Point.cpp lib/Grid.cpp lib/Functions.cpp lib/Integration.cpp lib/File.cpp)

find_package(Doxygen)
if(DOXYGEN_FOUND)
    add_custom_target(doc ALL
            COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile
            WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
            COMMENT "Generating API documentation with Doxygen"
            VERBATIM
    )
else()
    message(WARNING "Doxygen not found; documentation will not be generated.")
endif()