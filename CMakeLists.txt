cmake_minimum_required(VERSION 3.16)
project(Bookshop LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(Bookshop
    src/main.cpp
    src/core/bookshop.cpp
    src/storage/storage-manager.cpp
    src/ui/book-dialog.cpp
    src/ui/customer-dialog.cpp
    src/ui/main-window.cpp
)

target_include_directories(Bookshop PRIVATE src)
target_link_libraries(Bookshop PRIVATE Qt6::Widgets)
target_compile_options(Bookshop PRIVATE -Wall -Wextra)
target_compile_definitions(Bookshop PRIVATE DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data/")
