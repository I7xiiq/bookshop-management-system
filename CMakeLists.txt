cmake_minimum_required(VERSION 3.16)
project(Bookshop LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(Bookshop
    src/main.cpp
    src/core/bookshop.cpp
    src/storage/storage-manager.cpp
    src/ui/book-dialog.cpp
    src/ui/customer-dialog.cpp
    src/ui/main-window.cpp
    resources/resources.qrc
)

target_include_directories(Bookshop PRIVATE src)
target_link_libraries(Bookshop PRIVATE Qt6::Widgets)

if(MSVC)
    target_compile_options(Bookshop PRIVATE /W4)
else()
    target_compile_options(Bookshop PRIVATE -Wall -Wextra -Wpedantic)
endif()
