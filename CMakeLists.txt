cmake_minimum_required(VERSION 3.16)
project(HomeworkTracker)

set(CMAKE_CXX_STANDARD 17)

# Find SFML
find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

# Main executable
add_executable(HomeworkTracker
    src/main.cpp
    src/Task.cpp
    src/TaskManager.cpp
    src/MainWindow.cpp
)

# Include headers
target_include_directories(HomeworkTracker PRIVATE include)

# Link SFML
target_link_libraries(HomeworkTracker SFML::Graphics SFML::Window SFML::System)

# Test executables
add_executable(test_Task tests/test_Task.cpp src/Task.cpp)
target_include_directories(test_Task PRIVATE include)

add_executable(test_TaskManager tests/test_TaskManager.cpp src/Task.cpp src/TaskManager.cpp)
target_include_directories(test_TaskManager PRIVATE include)