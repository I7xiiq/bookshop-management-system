cmake_minimum_required(VERSION 3.16)
project(Bookshop LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(Bookshop main.cpp Bookshop.cpp MainWindow.cpp)
target_link_libraries(Bookshop PRIVATE Qt6::Widgets)
target_compile_options(Bookshop PRIVATE -Wall -Wextra)
target_compile_definitions(Bookshop PRIVATE DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data/")
