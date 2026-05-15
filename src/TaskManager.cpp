#include "TaskManager.h"

#include <algorithm>
#include <iostream>

// Adds a task to taskList and recentlyAdded, and records an ADD action on undoHistory
void TaskManager::addTask(Task t) {
    taskList.push_back(t);
    recentlyAdded.push(t);

    Action action;
    action.type = "ADD";
    action.task = t;
    action.index = static_cast<int>(taskList.size()) - 1;
    undoHistory.push(action);
}

// Removes the task at the given index from taskList and records a DELETE action on undoHistory
void TaskManager::deleteTask(int index) {
    if (index < 0 || index >= static_cast<int>(taskList.size())) {
        return;
    }

    Task removed = taskList[index];

    Action action;
    action.type = "DELETE";
    action.task = removed;
    action.index = index;
    undoHistory.push(action);

    taskList.erase(taskList.begin() + index);
}

// Marks the task at the given index as complete and records a COMPLETE action on undoHistory
void TaskManager::markComplete(int index) {
    if (index < 0 || index >= static_cast<int>(taskList.size())) {
        return;
    }

    Task previousState = taskList[index];

    Action action;
    action.type = "COMPLETE";
    action.task = previousState;
    action.index = index;
    undoHistory.push(action);

    taskList[index].markComplete();
}

// Reverses the most recent action stored in undoHistory
void TaskManager::undoLastAction() {
    if (undoHistory.empty()) {
        std::cout << "No actions to undo.\n";
        return;
    }

    Action action = undoHistory.top();

    if (action.type == "ADD") {
        if (!taskList.empty()) {
            taskList.pop_back();
        }
    } else if (action.type == "DELETE") {
        taskList.insert(taskList.begin() + action.index, action.task);
    } else if (action.type == "COMPLETE") {
        if (action.index >= 0 && action.index < static_cast<int>(taskList.size())) {
            taskList[action.index].setIsCompleted(false);
        }
    }

    undoHistory.pop();
}

// Sorts taskList by due date (dueDate string comparison)
void TaskManager::sortByDueDate() {
    std::sort(taskList.begin(), taskList.end(),
              [](const Task& a, const Task& b) {
                  return a.getDueDate() < b.getDueDate();
              });
}

// Returns all tasks in taskList whose class name matches className
std::vector<Task> TaskManager::filterByClass(const std::string& className) const {
    std::vector<Task> matches;
    for (const Task& task : taskList) {
        if (task.getClassName() == className) {
            matches.push_back(task);
        }
    }
    return matches;
}

// Returns all tasks in taskList whose completion status matches completed
std::vector<Task> TaskManager::filterByStatus(bool completed) const {
    std::vector<Task> matches;
    for (const Task& task : taskList) {
        if (task.getIsCompleted() == completed) {
            matches.push_back(task);
        }
    }
    return matches;
}

// Returns a copy of the full task list
std::vector<Task> TaskManager::getTaskList() const {
    return taskList;
}
