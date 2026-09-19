cmake_minimum_required(VERSION 3.10)
project(assist_cv_widget)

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

find_package(assist_image REQUIRED)
find_package(assist_image_widget REQUIRED)
find_package(assist_cv REQUIRED)
find_package(OpenCV REQUIRED)

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES})
target_link_libraries(${PROJECT_NAME} assist_image assist_image_widget assist_cv ${OpenCV_LIBS})

assist_create_autoload(${PROJECT_NAME}
    assist_cv
    assist_imgui
)
            
