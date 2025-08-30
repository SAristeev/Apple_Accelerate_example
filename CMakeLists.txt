cmake_minimum_required(VERSION 3.18)
project(Apple_Accelerate_example)

add_executable(${PROJECT_NAME} main.cpp)

target_link_libraries(${PROJECT_NAME} "-framework Accelerate")