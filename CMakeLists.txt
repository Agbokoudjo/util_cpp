cmake_minimum_required(VERSION 3.20) # version minimale de CMake
project(MonProjet VERSION 1.0.0 LANGUAGES CXX)

# Imposer C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Ajouter l'exécutable
add_executable(my_app test/index.cpp)
