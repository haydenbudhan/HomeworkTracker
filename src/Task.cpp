#include "Task.h"

#include <sstream>

// Constructs a Task with empty strings, priority 1 (Low), and isCompleted false
Task::Task()
    : assignmentName(""),
      className(""),
      dueDate(""),
      priority(1),
      isCompleted(false) {}

// Constructs a Task with the given assignment, class, due date, and priority
Task::Task(const std::string& assignmentName,
           const std::string& className,
           const std::string& dueDate,
           int priority,
           bool isCompleted)
    : assignmentName(assignmentName),
      className(className),
      dueDate(dueDate),
      priority(priority),
      isCompleted(isCompleted) {}

// Returns the assignment name
std::string Task::getAssignmentName() const {
    return assignmentName;
}

// Sets the assignment name
void Task::setAssignmentName(const std::string& assignmentName) {
    this->assignmentName = assignmentName;
}

// Returns the class name
std::string Task::getClassName() const {
    return className;
}

// Sets the class name
void Task::setClassName(const std::string& className) {
    this->className = className;
}

// Returns the due date
std::string Task::getDueDate() const {
    return dueDate;
}

// Sets the due date
void Task::setDueDate(const std::string& dueDate) {
    this->dueDate = dueDate;
}

// Returns the priority level (1=Low, 2=Medium, 3=High)
int Task::getPriority() const {
    return priority;
}

// Sets the priority level (1=Low, 2=Medium, 3=High)
void Task::setPriority(int priority) {
    this->priority = priority;
}

// Returns whether the task is completed
bool Task::getIsCompleted() const {
    return isCompleted;
}

// Sets whether the task is completed
void Task::setIsCompleted(bool isCompleted) {
    this->isCompleted = isCompleted;
}

// Marks this task as completed
void Task::markComplete() {
    isCompleted = true;
}

// Returns "Low", "Medium", or "High" based on the current priority value
std::string Task::getPriorityLabel() const {
    switch (priority) {
        case 1:
            return "Low";
        case 2:
            return "Medium";
        case 3:
            return "High";
        default:
            return "Unknown";
    }
}

// Returns a formatted string with all task details for display in the GUI
std::string Task::display() const {
    std::ostringstream out;
    out << "Assignment: " << assignmentName << '\n'
        << "Class: " << className << '\n'
        << "Due Date: " << dueDate << '\n'
        << "Priority: " << getPriorityLabel() << '\n'
        << "Status: " << (isCompleted ? "Completed" : "Incomplete");
    return out.str();
}
