cmake_minimum_required(VERSION 3.24)
project(Fallout4_VN_GenderSwap VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../extern/CommonLibF4RD/CommonLibF4" "${CMAKE_CURRENT_BINARY_DIR}/CommonLibF4")

add_library(${PROJECT_NAME} SHARED
    src/main.cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE CommonLibF4::CommonLibF4)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)