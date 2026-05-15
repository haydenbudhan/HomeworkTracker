#ifndef TASKMANAGER_H
#define TASKMANAGER_H

#include "Task.h"

#include <queue>
#include <stack>
#include <string>
#include <vector>

class TaskManager {
public:
    struct Action {
        std::string type;
        Task task;
        int index;
    };

private:
    std::vector<Task> taskList;
    std::queue<Task> recentlyAdded;
    std::stack<Action> undoHistory;

public:
    // Adds a task to taskList and recentlyAdded, and records an ADD action on undoHistory
    void addTask(Task t);

    // Removes the task at the given index from taskList and records a DELETE action on undoHistory
    void deleteTask(int index);

    // Marks the task at the given index as complete and records a COMPLETE action on undoHistory
    void markComplete(int index);

    // Reverses the most recent action stored in undoHistory
    void undoLastAction();

    // Sorts taskList by due date (dueDate string comparison)
    void sortByDueDate();

    // Returns all tasks in taskList whose class name matches className
    std::vector<Task> filterByClass(const std::string& className) const;

    // Returns all tasks in taskList whose completion status matches completed
    std::vector<Task> filterByStatus(bool completed) const;

    // Returns a copy of the full task list
    std::vector<Task> getTaskList() const;
};

#endif // TASKMANAGER_H
