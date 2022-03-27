cmake_minimum_required(VERSION 3.5)
project(ros2_cv_qt)

set(CMAKE_CXX_STANDARD 17)
add_compile_options(-Wall -Wextra -Wpedantic)

find_package( Eigen3 REQUIRED )
include_directories(${EIGEN3_INCLUDE_DIR})

include_directories(src/)

file(GLOB_RECURSE HEADER_FILES
    "src/*.h"
    "src/*.inl"
)

file(GLOB_RECURSE SOURCE_FILES
    "src/*.cpp"
)


set(CMAKE_AUTOMOC ON)
find_package(Qt5 COMPONENTS Core Widgets OpenGL REQUIRED)
find_package(SofaFramework_qt REQUIRED)
find_package(ros2_cv REQUIRED)

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES})
target_link_libraries(${PROJECT_NAME} SofaFramework_qt ros2_cv Qt5::Core Qt5::Widgets Qt5::OpenGL)

create_package()
