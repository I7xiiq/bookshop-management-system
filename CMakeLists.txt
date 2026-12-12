cmake_minimum_required(VERSION 3.16)
project(Bookshop LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(Bookshop main.cpp BookshopApp.cpp BookshopApp.h)
target_link_libraries(Bookshop PRIVATE Qt6::Widgets)
target_compile_definitions(Bookshop PRIVATE DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data/")