cmake_minimum_required(VERSION 3.21)
project(sdl-cpp VERSION 0.0.1)

find_package(SDL2 REQUIRED)

if (WIN32)
    add_compile_options(/std:c++14 /W4 /WX /permissive- /sdl)
else ()
    add_compile_options(-std=c++14 -Wall -Werror -pedantic -Wold-style-cast -Woverloaded-virtual -Wfloat-equal -Wwrite-strings -Wpointer-arith -Wconversion -Wshadow -Wredundant-decls -Winit-self -Wswitch-default -Wundef -Winline -Wunused -Wuninitialized)
endif ()

file(GLOB_RECURSE SDLCPP_SOURCES "${PROJECT_SOURCE_DIR}/src/sdl/*.cpp")
file(GLOB_RECURSE SDLCPP_HEADERS "${PROJECT_SOURCE_DIR}/include/sdl/*.h")

add_library(sdlcpp STATIC)
add_library(sdlcpp::sdlcpp ALIAS sdlcpp)
set_target_properties(sdlcpp PROPERTIES EXPORT_NAME "sdlcpp")
target_sources(sdlcpp 
    PRIVATE ${SDLCPP_SOURCES}
    PUBLIC FILE_SET sdlcpp_headers
        TYPE HEADERS
        FILES ${SDLCPP_HEADERS}
        BASE_DIRS "./include"
)
target_link_libraries(sdlcpp PUBLIC ${SDL2_LIBRARIES})

install(TARGETS sdlcpp
    EXPORT sdlcppTargets
    ARCHIVE DESTINATION lib
    FILE_SET sdlcpp_headers DESTINATION include
)

install(EXPORT sdlcppTargets
    NAMESPACE sdlcpp::
    DESTINATION lib/cmake/sdlcpp
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/sdlcppConfig.cmake.in"
"@PACKAGE_INIT@\n"
"find_package(SDL2 REQUIRED)\n"
"include(\"\${CMAKE_CURRENT_LIST_DIR}/sdlcppTargets.cmake\")\n"
)

include(CMakePackageConfigHelpers)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/sdlcppConfigVersion.cmake"
    COMPATIBILITY SameMajorVersion
)
configure_file("${CMAKE_CURRENT_BINARY_DIR}/sdlcppConfig.cmake.in" sdlcppConfig.cmake @ONLY)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/sdlcppConfigVersion.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/sdlcppConfig.cmake"
    DESTINATION lib/cmake/sdlcpp
)

add_executable(sdltest)
target_sources(sdltest PRIVATE src/main.cpp)
target_link_libraries(sdltest PRIVATE sdlcpp)

add_executable(event_example)
target_sources(event_example PRIVATE examples/event.cpp)
target_link_libraries(event_example PRIVATE sdlcpp)

add_executable(window_example)
target_sources(window_example PRIVATE examples/window.cpp)
target_link_libraries(window_example PRIVATE sdlcpp)
add_custom_command(TARGET window_example
        PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${PROJECT_SOURCE_DIR}/examples/assets
        ${CMAKE_CURRENT_BINARY_DIR}/assets
)
