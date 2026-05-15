#include "TaskManager.h"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

void report(const std::string& testName, bool passed) {
    std::cout << testName << ": " << (passed ? "PASS" : "FAIL") << '\n';
}

int main() {
    // addTask() correctly adds a task to the task list
    {
        TaskManager manager;
        Task task("Homework 1", "CS 101", "2026-05-01", 2);
        manager.addTask(task);
        const std::vector<Task> tasks = manager.getTaskList();
        report("addTask - adds to task list",
               tasks.size() == 1 && tasks[0].getAssignmentName() == "Homework 1");
    }

    // addTask() updates task list size (recentlyAdded is updated on each add)
    {
        TaskManager manager;
        manager.addTask(Task("Task A", "Math", "2026-05-10", 1));
        report("addTask - task list size after first add",
               manager.getTaskList().size() == 1);

        manager.addTask(Task("Task B", "Math", "2026-05-11", 2));
        report("addTask - task list size after second add",
               manager.getTaskList().size() == 2);
    }

    // deleteTask() removes the correct task at a given index
    {
        TaskManager manager;
        manager.addTask(Task("First", "Class A", "2026-05-01", 1));
        manager.addTask(Task("Second", "Class A", "2026-05-02", 2));
        manager.addTask(Task("Third", "Class A", "2026-05-03", 3));
        manager.deleteTask(1);

        const std::vector<Task> tasks = manager.getTaskList();
        const bool correct =
            tasks.size() == 2 &&
            tasks[0].getAssignmentName() == "First" &&
            tasks[1].getAssignmentName() == "Third";
        report("deleteTask - removes task at index", correct);
    }

    // deleteTask() does nothing when given an invalid index
    {
        TaskManager manager;
        manager.addTask(Task("Only Task", "Class A", "2026-05-01", 1));
        manager.deleteTask(-1);
        manager.deleteTask(5);
        report("deleteTask - invalid index does nothing",
               manager.getTaskList().size() == 1 &&
               manager.getTaskList()[0].getAssignmentName() == "Only Task");
    }

    // markComplete() correctly marks the task at a given index as complete
    {
        TaskManager manager;
        manager.addTask(Task("Complete Me", "Class B", "2026-05-05", 2));
        manager.markComplete(0);
        report("markComplete - marks task complete",
               manager.getTaskList()[0].getIsCompleted() == true);
    }

    // markComplete() does nothing when given an invalid index
    {
        TaskManager manager;
        manager.addTask(Task("Stay Incomplete", "Class B", "2026-05-05", 2));
        manager.markComplete(3);
        report("markComplete - invalid index does nothing",
               manager.getTaskList()[0].getIsCompleted() == false);
    }

    // undoLastAction() correctly undoes an ADD
    {
        TaskManager manager;
        manager.addTask(Task("Keep", "Class C", "2026-05-01", 1));
        manager.addTask(Task("Remove", "Class C", "2026-05-02", 2));
        manager.undoLastAction();

        const std::vector<Task> tasks = manager.getTaskList();
        report("undoLastAction - undoes ADD",
               tasks.size() == 1 && tasks[0].getAssignmentName() == "Keep");
    }

    // undoLastAction() correctly undoes a DELETE
    {
        TaskManager manager;
        manager.addTask(Task("First", "Class D", "2026-05-01", 1));
        manager.addTask(Task("Second", "Class D", "2026-05-02", 2));
        manager.addTask(Task("Third", "Class D", "2026-05-03", 3));
        manager.deleteTask(1);
        manager.undoLastAction();

        const std::vector<Task> tasks = manager.getTaskList();
        const bool correct =
            tasks.size() == 3 &&
            tasks[0].getAssignmentName() == "First" &&
            tasks[1].getAssignmentName() == "Second" &&
            tasks[2].getAssignmentName() == "Third";
        report("undoLastAction - undoes DELETE", correct);
    }

    // undoLastAction() correctly undoes a COMPLETE
    {
        TaskManager manager;
        manager.addTask(Task("Undo Complete", "Class E", "2026-05-07", 3));
        manager.markComplete(0);
        manager.undoLastAction();
        report("undoLastAction - undoes COMPLETE",
               manager.getTaskList()[0].getIsCompleted() == false);
    }

    // undoLastAction() prints a message when there is nothing to undo
    {
        TaskManager manager;
        std::ostringstream output;
        std::streambuf* previousBuffer = std::cout.rdbuf(output.rdbuf());
        manager.undoLastAction();
        std::cout.rdbuf(previousBuffer);
        report("undoLastAction - message when empty",
               output.str() == "No actions to undo.\n");
    }

    // sortByDueDate() correctly sorts tasks by due date string
    {
        TaskManager manager;
        manager.addTask(Task("Late", "Class F", "2026-12-01", 1));
        manager.addTask(Task("Early", "Class F", "2026-01-01", 2));
        manager.addTask(Task("Middle", "Class F", "2026-06-01", 3));
        manager.sortByDueDate();

        const std::vector<Task> tasks = manager.getTaskList();
        const bool correct =
            tasks[0].getDueDate() == "2026-01-01" &&
            tasks[1].getDueDate() == "2026-06-01" &&
            tasks[2].getDueDate() == "2026-12-01";
        report("sortByDueDate - sorts by due date", correct);
    }

    // filterByClass() returns only tasks matching the given class name
    {
        TaskManager manager;
        manager.addTask(Task("Math HW", "Math 150", "2026-05-01", 1));
        manager.addTask(Task("History Essay", "History 101", "2026-05-02", 2));
        manager.addTask(Task("Math Quiz", "Math 150", "2026-05-03", 3));

        const std::vector<Task> mathTasks = manager.filterByClass("Math 150");
        const bool correct =
            mathTasks.size() == 2 &&
            mathTasks[0].getAssignmentName() == "Math HW" &&
            mathTasks[1].getAssignmentName() == "Math Quiz";
        report("filterByClass - returns matching tasks", correct);
    }

    // filterByStatus() returns only tasks matching the given completion status
    {
        TaskManager manager;
        manager.addTask(Task("Done", "Class G", "2026-05-01", 1, true));
        manager.addTask(Task("Not Done", "Class G", "2026-05-02", 2, false));
        manager.addTask(Task("Also Done", "Class G", "2026-05-03", 3, true));

        const std::vector<Task> completed = manager.filterByStatus(true);
        const std::vector<Task> incomplete = manager.filterByStatus(false);

        const bool completedCorrect =
            completed.size() == 2 &&
            completed[0].getAssignmentName() == "Done" &&
            completed[1].getAssignmentName() == "Also Done";
        const bool incompleteCorrect =
            incomplete.size() == 1 &&
            incomplete[0].getAssignmentName() == "Not Done";

        report("filterByStatus - returns completed tasks", completedCorrect);
        report("filterByStatus - returns incomplete tasks", incompleteCorrect);
    }

    return 0;
}
