cmake_minimum_required(VERSION 3.10)
project(NeuralNetwork)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
set(NN_SOURCES
    src/NeuralNetwork.cpp
)


add_executable(train_xor examples/train_xor.cpp ${NN_SOURCES})
add_executable(inference_house_price examples/inference_house_price.cpp ${NN_SOURCES})
add_executable(train_iris examples/train_iris.cpp ${NN_SOURCES})
add_executable(activity_recognition examples/activity_recognition.cpp ${NN_SOURCES})

# Set include directories for all targets
target_include_directories(train_xor PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_include_directories(inference_house_price PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_include_directories(train_iris PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_include_directories(activity_recognition PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_include_directories(activity_recognition PRIVATE ${PROJECT_SOURCE_DIR}/support)
target_include_directories(activity_recognition PRIVATE ${PROJECT_SOURCE_DIR})

# Compiler flags
if(MSVC)
    target_compile_options(train_xor PRIVATE /W4 $<$<CONFIG:Debug>:/Zi>)
    target_compile_options(inference_house_price PRIVATE /W4 $<$<CONFIG:Debug>:/Zi>)
    target_compile_options(train_iris PRIVATE /W4 $<$<CONFIG:Debug>:/Zi>)
    target_compile_options(activity_recognition PRIVATE /W4 $<$<CONFIG:Debug>:/Zi>)
else()
    target_compile_options(train_xor PRIVATE -Wall -Wextra -Wpedantic $<$<CONFIG:Debug>:-g>)
    target_compile_options(inference_house_price PRIVATE -Wall -Wextra -Wpedantic $<$<CONFIG:Debug>:-g>)
    target_compile_options(train_iris PRIVATE -Wall -Wextra -Wpedantic $<$<CONFIG:Debug>:-g>)
    target_compile_options(activity_recognition PRIVATE -Wall -Wextra -Wpedantic $<$<CONFIG:Debug>:-g>)
endif()
