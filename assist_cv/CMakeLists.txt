cmake_minimum_required(VERSION 3.10)
project(assist_cv)

set(CMAKE_CXX_STANDARD 17)

find_package( Eigen3 REQUIRED )
include_directories(${EIGEN3_INCLUDE_DIR})

include_directories(src/)

file(GLOB_RECURSE HEADER_FILES CONFIGURE_DEPENDS
    "src/*.h"
    "src/*.inl"
)

file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS
    "src/*.cpp"
)

find_package(assist_image REQUIRED)
find_package(assist_utils REQUIRED)
find_package(OpenCV REQUIRED)

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES})
target_link_libraries(${PROJECT_NAME} assist_image assist_utils ${OpenCV_LIBS})

assist_create_plugin(${PROJECT_NAME}
    description [[OpenCV image-processing bridge for Assist]]
    icon [[
circle 178 180 92 18 red
circle 334 180 92 18 green
circle 256 330 92 18 blue
circle-filled 178 180 24 red
circle-filled 334 180 24 green
circle-filled 256 330 24 blue
text 256 256 72 white CV
]])
