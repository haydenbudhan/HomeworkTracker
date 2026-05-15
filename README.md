# Homework & Assignment Tracker

A C++ desktop application that helps students organize their school assignments in one place.

## Features
- Add assignments with name, class, due date, and priority level
- View all assignments in a list
- Mark assignments as complete
- Delete assignments
- Undo the last action
- Sort assignments by due date

## Technologies
- C++ 17
- SFML 3.0 (GUI)
- CMake (build system)

## Prerequisites
- Mac with Homebrew installed
- SFML: `brew install sfml`
- CMake: `brew install cmake`

## How to Build and Run
```bash
git clone https://github.com/haydenbudhan/HomeworkTracker.git
cd HomeworkTracker
mkdir build
cd build
cmake ..
cmake --build .
./HomeworkTracker
```

## Project Structure
HomeworkTracker/
├── include/
│   ├── Task.h
│   ├── TaskManager.h
│   └── MainWindow.h
├── src/
│   ├── Task.cpp
│   ├── TaskManager.cpp
│   ├── MainWindow.cpp
│   └── main.cpp
├── tests/
│   ├── test_Task.cpp
│   └── test_TaskManager.cpp
└── CMakeLists.txt

## Data Structures Used
- **vector** — stores the full task list
- **queue** — stores recently added tasks in order
- **stack** — stores past actions for undo functionality

## Classes
- **Task** — represents a single assignment
- **TaskManager** — handles all application logic
- **MainWindow** — controls the SFML GUI
