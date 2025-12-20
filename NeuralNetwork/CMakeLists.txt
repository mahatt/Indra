cmake_minimum_required(VERSION 3.10)
project(NeuralNetwork)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
set(NN_SOURCES
    src/NeuralNetwork.cpp
)

# Add the training example executable
add_executable(train_xor examples/train_xor.cpp ${NN_SOURCES})

# Add the inference example executable
add_executable(inference_house_price examples/inference_house_price.cpp ${NN_SOURCES})

# Set include directories for both targets
target_include_directories(train_xor PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_include_directories(inference_house_price PRIVATE ${PROJECT_SOURCE_DIR}/include)

# Compiler flags
if(MSVC)
    target_compile_options(train_xor PRIVATE /W4)
    target_compile_options(inference_house_price PRIVATE /W4)
else()
    target_compile_options(train_xor PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(inference_house_price PRIVATE -Wall -Wextra -Wpedantic)
endif()
