cmake_minimum_required(VERSION 3.13)

project(CyberPetSimulator CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(cyber_pet
    src/main.cpp
    src/pet_engine.cpp
    src/display_driver.cpp
)