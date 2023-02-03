cmake_minimum_required(VERSION 3.5)
project(ros2_cv_task)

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
file(GLOB_RECURSE TODO_FILES
        "todo/*.h"
        "todo/*.inl"
        "todo/*.cpp"
        )
set_source_files_properties(${TODO_FILES} PROPERTIES HEADER_FILE_ONLY TRUE)


find_package(ros2_image_data REQUIRED)
find_package(ros2_cv_data REQUIRED)
find_package(OpenCV REQUIRED)

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES} ${TODO_FILES})
target_link_libraries(${PROJECT_NAME} ros2_image_data ros2_cv_data ${OpenCV_LIBS})

create_package()
