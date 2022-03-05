cmake_minimum_required(VERSION 3.5)
project(graphcv)

# Default to C++17
#if (NOT CMAKE_CXX_STANDARD)
    set(CMAKE_CXX_STANDARD 17)
#endif ()

if (CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif ()

find_package( Eigen3 REQUIRED )
include_directories(${EIGEN3_INCLUDE_DIR})

include_directories(src/)

file(GLOB_RECURSE HEADER_FILES
    "../src/sofa/*.h"
    "../src/sofa/*.inl"
    "../src/opencvplugin/*.h"
    "../src/opencvplugin/*.inl"
    "../src/sofaPort/*.h"
    "../src/sofaPort/*.inl"
)

file(GLOB_RECURSE SOURCE_FILES
    "main.cpp"
    "../src/sofa/*.cpp"
    "../src/opencvplugin/*.cpp"
    "../src/sofaPort/*.cpp"
)

set(CMAKE_AUTOMOC ON)
find_package(Qt5 COMPONENTS Core Widgets Network REQUIRED)
find_package(OpenCV REQUIRED)

find_package(std_msgs REQUIRED)
find_package(rclcpp REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(Threads REQUIRED)

include_directories("../src")

add_executable(${PROJECT_NAME} ${SOURCE_FILES} ${HEADER_FILES})
target_link_libraries(${PROJECT_NAME}
                      Qt5::Core Qt5::Widgets Qt5::Network
                      ${OpenCV_LIBS}
                      glut GL GLU GLEW
                      stdc++fs Threads::Threads)



