cmake_minimum_required(VERSION 3.21)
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
            src/gotogoal.cpp
            src/inport.cpp)

add_library(blocksim::blocksim ALIAS blocksim)
add_library(blocksim_warnings INTERFACE)
target_compile_options(blocksim_warnings INTERFACE -Wall -Wextra -Wshadow -Wconversion)

target_include_directories(blocksim PUBLIC include)
target_compile_features(blocksim PUBLIC cxx_std_20)
target_link_libraries(blocksim PRIVATE blocksim_warnings)

if(PROJECT_IS_TOP_LEVEL)
    add_executable(sim main.cpp)
    add_executable(gain_demo gain_demo.cpp)
    add_executable(oscillator oscillator.cpp)
    add_executable(robot robot_goto.cpp)


    target_link_libraries(sim PRIVATE blocksim blocksim_warnings)
    target_link_libraries(gain_demo PRIVATE blocksim blocksim_warnings)
    target_link_libraries(oscillator PRIVATE blocksim blocksim_warnings)
    target_link_libraries(robot PRIVATE blocksim blocksim_warnings)
endif()