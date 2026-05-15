#include "Task.h"

#include <iostream>
#include <string>

void report(const std::string& testName, bool passed) {
    std::cout << testName << ": " << (passed ? "PASS" : "FAIL") << '\n';
}

int main() {
    // Constructor sets all five data members
    Task task("Essay Draft", "English 201", "2026-05-20", 2, true);
    report("Constructor - assignmentName", task.getAssignmentName() == "Essay Draft");
    report("Constructor - className", task.getClassName() == "English 201");
    report("Constructor - dueDate", task.getDueDate() == "2026-05-20");
    report("Constructor - priority", task.getPriority() == 2);
    report("Constructor - isCompleted", task.getIsCompleted() == true);

    Task defaultCompleted("Lab Report", "Chemistry", "2026-06-01", 1);
    report("Constructor - isCompleted defaults to false",
           defaultCompleted.getIsCompleted() == false);

    // Getters return correct values
    report("Getter - getAssignmentName", task.getAssignmentName() == "Essay Draft");
    report("Getter - getClassName", task.getClassName() == "English 201");
    report("Getter - getDueDate", task.getDueDate() == "2026-05-20");
    report("Getter - getPriority", task.getPriority() == 2);
    report("Getter - getIsCompleted", task.getIsCompleted() == true);

    // Setters update values
    task.setAssignmentName("Final Essay");
    report("Setter - setAssignmentName", task.getAssignmentName() == "Final Essay");

    task.setClassName("English 301");
    report("Setter - setClassName", task.getClassName() == "English 301");

    task.setDueDate("2026-05-25");
    report("Setter - setDueDate", task.getDueDate() == "2026-05-25");

    task.setPriority(3);
    report("Setter - setPriority", task.getPriority() == 3);

    task.setIsCompleted(false);
    report("Setter - setIsCompleted", task.getIsCompleted() == false);

    // markComplete sets isCompleted to true
    task.markComplete();
    report("markComplete", task.getIsCompleted() == true);

    // getPriorityLabel returns expected labels
    Task lowPriority("A", "B", "C", 1);
    report("getPriorityLabel - priority 1", lowPriority.getPriorityLabel() == "Low");

    Task mediumPriority("A", "B", "C", 2);
    report("getPriorityLabel - priority 2", mediumPriority.getPriorityLabel() == "Medium");

    Task highPriority("A", "B", "C", 3);
    report("getPriorityLabel - priority 3", highPriority.getPriorityLabel() == "High");

    Task unknownPriority("A", "B", "C", 99);
    report("getPriorityLabel - unknown value", unknownPriority.getPriorityLabel() == "Unknown");

    // display returns a properly formatted string
    Task displayTask("Problem Set 4", "Math 150", "2026-04-10", 3, false);
    const std::string expectedDisplay =
        "Assignment: Problem Set 4\n"
        "Class: Math 150\n"
        "Due Date: 2026-04-10\n"
        "Priority: High\n"
        "Status: Incomplete";
    report("display - formatted output", displayTask.display() == expectedDisplay);

    Task completedDisplayTask("Quiz 2", "History", "2026-03-15", 1, true);
    const std::string expectedCompletedDisplay =
        "Assignment: Quiz 2\n"
        "Class: History\n"
        "Due Date: 2026-03-15\n"
        "Priority: Low\n"
        "Status: Completed";
    report("display - completed status",
           completedDisplayTask.display() == expectedCompletedDisplay);

    return 0;
}
