cmake_minimum_required(VERSION 3.5)
project(assist_cv_gdcm)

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
find_package(OpenCV REQUIRED)
find_package(assist_cv REQUIRED)
find_package(assist_core REQUIRED)
find_package(GDCM REQUIRED)

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES})
target_link_libraries(${PROJECT_NAME} assist_image ${OpenCV_LIBS}
    assist_image
    assist_cv
    assist_core
    gdcmCommon
    gdcmDICT
    gdcmDSED
    gdcmIOD
    gdcmjpeg12
    gdcmjpeg16
    gdcmjpeg8
    gdcmMEXD
    gdcmMSFF)

create_package()
