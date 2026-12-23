cmake_minimum_required(VERSION 3.20)

project(blocksim LANGUAGES CXX)

add_library(blocksim STATIC
            src/block.cpp 
            src/constant.cpp 
            src/gain.cpp 
            src/integrator.cpp 
            src/model.cpp 
            src/sum.cpp)

target_include_directories(blocksim PUBLIC include)
target_compile_features(blocksim PUBLIC cxx_std_20)
target_compile_options(blocksim PRIVATE -Wall -Wextra -Wshadow -Wconversion)

add_executable(sim main.cpp)
add_executable(gain_demo gain_demo.cpp)


target_link_libraries(sim PRIVATE blocksim)
target_link_libraries(gain_demo PRIVATE blocksim)


target_compile_options(sim PRIVATE -Wall -Wextra -Wshadow -Wconversion)
target_compile_options(gain_demo PRIVATE -Wall -Wextra -Wshadow -Wconversion)