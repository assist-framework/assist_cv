cmake_minimum_required(VERSION 3.5)
project(ros2_cv)

# Default to C++17
#if (NOT CMAKE_CXX_STANDARD)
    set(CMAKE_CXX_STANDARD 17)
#endif ()

if (CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif ()

find_package( Eigen3 REQUIRED )
include_directories(${EIGEN3_INCLUDE_DIR})

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(ament_cmake_auto REQUIRED)

include_directories(src/)

set(required_dependencies
        "rclcpp"
        "std_msgs"
        "geometry_msgs"
        "cv_bridge"
        "sensor_msgs"
)
ament_auto_find_build_dependencies(REQUIRED ${required_dependencies})

file(GLOB_RECURSE HEADER_FILES
    "src/*.h"
    "src/*.inl"
)

file(GLOB_RECURSE SOURCE_FILES
    "src/*.cpp"
)

set(CMAKE_AUTOMOC ON)
find_package(Qt5 COMPONENTS Core Widgets Network REQUIRED)
find_package(OpenCV REQUIRED)

find_package(std_msgs REQUIRED)
find_package(rclcpp REQUIRED)
find_package(cv_bridge REQUIRED)

add_executable(${PROJECT_NAME} ${SOURCE_FILES} ${HEADER_FILES})
ament_target_dependencies(${PROJECT_NAME} ${required_dependencies})
target_link_libraries(${PROJECT_NAME}
                      Qt5::Core Qt5::Widgets Qt5::Network
                      ${OpenCV_LIBS}
                      glut GL GLU GLEW
                      stdc++fs)

install(TARGETS
        ${PROJECT_NAME}
        DESTINATION lib/${PROJECT_NAME})

install(DIRECTORY
        launch
        DESTINATION share/${PROJECT_NAME}
        )

ament_export_dependencies(${required_dependencies})

ament_auto_package()
