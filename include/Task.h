#ifndef TASK_H
#define TASK_H

#include <string>

class Task {
private:
    std::string assignmentName;
    std::string className;
    std::string dueDate;
    int priority;
    bool isCompleted;

public:
    // Constructs a Task with empty strings, priority 1 (Low), and isCompleted false
    Task();

    // Constructs a Task with the given assignment, class, due date, and priority; isCompleted defaults to false
    Task(const std::string& assignmentName,
         const std::string& className,
         const std::string& dueDate,
         int priority,
         bool isCompleted = false);

    // Returns the assignment name
    std::string getAssignmentName() const;

    // Sets the assignment name
    void setAssignmentName(const std::string& assignmentName);

    // Returns the class name
    std::string getClassName() const;

    // Sets the class name
    void setClassName(const std::string& className);

    // Returns the due date
    std::string getDueDate() const;

    // Sets the due date
    void setDueDate(const std::string& dueDate);

    // Returns the priority level (1=Low, 2=Medium, 3=High)
    int getPriority() const;

    // Sets the priority level (1=Low, 2=Medium, 3=High)
    void setPriority(int priority);

    // Returns whether the task is completed
    bool getIsCompleted() const;

    // Sets whether the task is completed
    void setIsCompleted(bool isCompleted);

    // Marks this task as completed
    void markComplete();

    // Returns "Low", "Medium", or "High" based on the current priority value
    std::string getPriorityLabel() const;

    // Returns a formatted string with all task details for display in the GUI
    std::string display() const;
};

#endif // TASK_H
