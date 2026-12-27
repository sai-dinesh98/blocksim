cmake_minimum_required(VERSION 3.20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(blocksim LANGUAGES CXX)

add_library(blocksim STATIC
            src/block.cpp 
            src/constant.cpp 
            src/gain.cpp 
            src/integrator.cpp 
            src/model.cpp 
            src/sum.cpp
            src/function.cpp
            src/product.cpp
            src/signal.cpp
            src/selector.cpp
            src/gotogoal.cpp)

add_library(project_warings INTERFACE)
target_compile_options(project_warings INTERFACE -Wall -Wextra -Wshadow -Wconversion)

target_include_directories(blocksim PUBLIC include)
target_compile_features(blocksim PUBLIC cxx_std_20)
target_link_libraries(blocksim PRIVATE project_warings)

add_executable(sim main.cpp)
add_executable(gain_demo gain_demo.cpp)
add_executable(oscillator oscillator.cpp)
add_executable(robot robot_goto.cpp)


target_link_libraries(sim PRIVATE blocksim project_warings)
target_link_libraries(gain_demo PRIVATE blocksim project_warings)
target_link_libraries(oscillator PRIVATE blocksim project_warings)
target_link_libraries(robot PRIVATE blocksim project_warings)
