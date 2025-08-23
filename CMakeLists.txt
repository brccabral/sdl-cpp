cmake_minimum_required(VERSION 3.21)
project(sdl-cpp)

find_package(SDL2 REQUIRED)

if (WIN32)
    add_compile_options(/std:c++14 /W4 /WX /permissive- /sdl)
else ()
    add_compile_options(-std=c++14 -Wall -Werror -pedantic -Wold-style-cast -Woverloaded-virtual -Wfloat-equal -Wwrite-strings -Wpointer-arith -Wconversion -Wshadow -Wredundant-decls -Winit-self -Wswitch-default -Wundef -Winline -Wunused -Wuninitialized)
endif ()

add_library(${PROJECT_NAME})
file(GLOB_RECURSE SDLCPP_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/sdl/*.cpp")
target_sources(${PROJECT_NAME} PRIVATE ${SDLCPP_SOURCES})
target_include_directories(${PROJECT_NAME} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include" ${SDL2_INCLUDE_DIR})
target_link_libraries(${PROJECT_NAME} PUBLIC ${SDL2_LIBRARIES})

add_executable(sdltest)
target_sources(sdltest PRIVATE src/main.cpp)
target_link_libraries(sdltest PRIVATE ${PROJECT_NAME})

add_executable(event_example)
target_sources(event_example PRIVATE examples/event.cpp)
target_link_libraries(event_example PRIVATE ${PROJECT_NAME})

add_executable(event_window)
target_sources(event_window PRIVATE examples/window.cpp)
target_link_libraries(event_window PRIVATE ${PROJECT_NAME})
add_custom_command(TARGET event_window
        PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${PROJECT_SOURCE_DIR}/examples/assets
        ${CMAKE_CURRENT_BINARY_DIR}/assets
)
