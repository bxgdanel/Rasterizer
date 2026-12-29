cmake_minimum_required(VERSION 3.16)
project(rasterizer LANGUAGES CXX)

# Standardul C++ (ex: C++17, C++20, C++23)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON) # echivalent cu -std=c++20 in loc de -std=gnu++20

file(GLOB_RECURSE SOURCES
    "display/*.cpp"
    "domain/*.cpp"
    "render/*.cpp"
    "util/*.cpp"
    "main.cpp"
)

add_executable(rasterizer ${SOURCES})

# Unde să caute fișierele header (.h / .hpp)
target_include_directories(rasterizer PRIVATE
    display
    domain
    render
    util
)

# Flag-urile tale pentru g++ (doar pentru acest executabil)
target_compile_options(rasterizer PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -lgdi32
    # -O2 sau -g le controlezi de obicei prin tipul de build (Release/Debug)
)

# Dacă ai nevoie să legi biblioteci (ex: pthread, math, etc.)
# target_link_libraries(aplicatie PRIVATE pthread m)