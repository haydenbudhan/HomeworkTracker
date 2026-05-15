#include "MainWindow.h"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>

#include <algorithm>
#include <cctype>
#include <sstream>
#include <string>

namespace {

constexpr float kTaskRowHeight = 100.f;
constexpr float kListTop = 330.f;
constexpr float kListLeft = 240.f;
constexpr float kListWidth = 620.f;

// Returns the screen rectangle for an input field (0=name through 3=priority)
sf::FloatRect inputFieldRect(int field) {
    return {{180.f, 20.f + field * 48.f}, {400.f, 36.f}};
}

// Returns the screen rectangle for a toolbar button
sf::FloatRect buttonRect(int button) {
    const float y = 260.f;
    switch (button) {
        case 0:
            return {{20.f, y}, {90.f, 34.f}};
        case 1:
            return {{120.f, y}, {90.f, 34.f}};
        case 2:
            return {{220.f, y}, {150.f, 34.f}};
        case 3:
            return {{380.f, y}, {90.f, 34.f}};
        default:
            return {{480.f, y}, {90.f, 34.f}};
    }
}

// Returns true if a point lies inside a rectangle
bool pointInRect(const sf::FloatRect& rect, sf::Vector2i point) {
    return rect.contains(sf::Vector2f(static_cast<float>(point.x), static_cast<float>(point.y)));
}

} // namespace

// Creates the window, loads the font, and initializes UI state
MainWindow::MainWindow()
    : window(sf::VideoMode({900, 700}), "Homework Tracker"),
      statusText(font, "", 18),
      selectedIndex(-1),
      activeField(0) {
    if (!font.openFromFile("/System/Library/Fonts/Helvetica.ttc")) {
        statusText.setString("Failed to load font");
    }

    inputName.clear();
    inputClass.clear();
    inputDueDate.clear();
    inputPriority.clear();

    statusText.setFillColor(sf::Color::White);
    statusText.setPosition({20.f, 660.f});
}

// Runs the main application loop until the window is closed
void MainWindow::run() {
    while (window.isOpen()) {
        handleEvents();
        updateDisplay();
        render();
    }
}

// Processes keyboard, mouse, and window events each frame
void MainWindow::handleEvents() {
    while (const std::optional event = window.pollEvent()) {
        // Close the application when the user closes the window
        if (event->is<sf::Event::Closed>()) {
            window.close();
            continue;
        }

        // Handle mouse clicks for task selection, buttons, and input fields
        if (const auto* mousePress = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mousePress->button != sf::Mouse::Button::Left) {
                continue;
            }

            const sf::Vector2i click = mousePress->position;

            // Select a task when the user clicks in the list area
            const sf::FloatRect listArea{{kListLeft, kListTop}, {kListWidth, 320.f}};
            if (pointInRect(listArea, click)) {
                const int index = static_cast<int>((click.y - kListTop) / kTaskRowHeight);
                const std::vector<Task> tasks = manager.getTaskList();
                if (index >= 0 && index < static_cast<int>(tasks.size())) {
                    selectedIndex = index;
                }
                continue;
            }

            // Add a new task from the input fields
            if (pointInRect(buttonRect(0), click)) {
                int priority = 1;
                if (!inputPriority.empty()) {
                    try {
                        priority = std::stoi(inputPriority);
                    } catch (...) {
                        priority = 1;
                    }
                }

                Task newTask(inputName, inputClass, inputDueDate, priority);
                manager.addTask(newTask);

                inputName.clear();
                inputClass.clear();
                inputDueDate.clear();
                inputPriority.clear();
                activeField = 0;
                selectedIndex = -1;
                statusText.setString("Task added successfully");
                continue;
            }

            // Delete the selected task
            if (pointInRect(buttonRect(1), click)) {
                manager.deleteTask(selectedIndex);
                selectedIndex = -1;
                statusText.setString("Task deleted");
                continue;
            }

            // Mark the selected task complete
            if (pointInRect(buttonRect(2), click)) {
                manager.markComplete(selectedIndex);
                statusText.setString("Task marked complete");
                continue;
            }

            // Undo the most recent action
            if (pointInRect(buttonRect(3), click)) {
                manager.undoLastAction();
                statusText.setString("Action undone");
                continue;
            }

            // Sort tasks by due date
            if (pointInRect(buttonRect(4), click)) {
                manager.sortByDueDate();
                selectedIndex = -1;
                statusText.setString("Sorted by due date");
                continue;
            }

            // Focus an input field when the user clicks inside it
            for (int field = 0; field < 4; ++field) {
                if (pointInRect(inputFieldRect(field), click)) {
                    activeField = field;
                    break;
                }
            }
            continue;
        }

        // Handle backspace for the active input field
        if (const auto* keyPress = event->getIf<sf::Event::KeyPressed>()) {
            if (keyPress->code == sf::Keyboard::Key::Backspace) {
                std::string* activeInput = nullptr;
                switch (activeField) {
                    case 0:
                        activeInput = &inputName;
                        break;
                    case 1:
                        activeInput = &inputClass;
                        break;
                    case 2:
                        activeInput = &inputDueDate;
                        break;
                    case 3:
                        activeInput = &inputPriority;
                        break;
                    default:
                        break;
                }

                if (activeInput != nullptr && !activeInput->empty()) {
                    activeInput->pop_back();
                }
            }
            continue;
        }

        // Append typed characters to the active input field
        if (const auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
            const char32_t unicode = textEntered->unicode;
            if (unicode < 32 || unicode > 126) {
                continue;
            }

            const char character = static_cast<char>(unicode);
            switch (activeField) {
                case 0:
                    inputName.push_back(character);
                    break;
                case 1:
                    inputClass.push_back(character);
                    break;
                case 2:
                    inputDueDate.push_back(character);
                    break;
                case 3:
                    if (std::isdigit(static_cast<unsigned char>(character))) {
                        inputPriority.push_back(character);
                    }
                    break;
                default:
                    break;
            }
        }
    }
}

// Draws the window contents each frame
void MainWindow::render() {
    // Clear the window with a dark background
    window.clear(sf::Color(30, 30, 40));

    const std::vector<Task> tasks = manager.getTaskList();

    // Draw input field boxes, labels, and current input values
    const char* fieldLabels[] = {"Assignment:", "Class:", "Due Date:", "Priority:"};
    const std::string* fieldValues[] = {&inputName, &inputClass, &inputDueDate, &inputPriority};

    for (int field = 0; field < 4; ++field) {
        const sf::FloatRect bounds = inputFieldRect(field);

        sf::RectangleShape box({bounds.size.x, bounds.size.y});
        box.setPosition(bounds.position);
        box.setFillColor(sf::Color(50, 50, 60));
        box.setOutlineThickness(field == activeField ? 2.f : 1.f);
        box.setOutlineColor(field == activeField ? sf::Color(120, 170, 255) : sf::Color(90, 90, 100));
        window.draw(box);

        sf::Text label(font, fieldLabels[field], 16);
        label.setFillColor(sf::Color(200, 200, 210));
        label.setPosition({20.f, bounds.position.y + 8.f});
        window.draw(label);

        sf::Text value(font, *fieldValues[field], 16);
        value.setFillColor(sf::Color::White);
        value.setPosition({bounds.position.x + 10.f, bounds.position.y + 8.f});
        window.draw(value);
    }

    // Draw toolbar buttons
    const char* buttonLabels[] = {"Add", "Delete", "Mark Complete", "Undo", "Sort"};
    for (int button = 0; button < 5; ++button) {
        const sf::FloatRect bounds = buttonRect(button);

        sf::RectangleShape buttonShape({bounds.size.x, bounds.size.y});
        buttonShape.setPosition(bounds.position);
        buttonShape.setFillColor(sf::Color(70, 90, 120));
        buttonShape.setOutlineThickness(1.f);
        buttonShape.setOutlineColor(sf::Color(110, 130, 160));
        window.draw(buttonShape);

        sf::Text label(font, buttonLabels[button], 15);
        label.setFillColor(sf::Color::White);
        const sf::FloatRect textBounds = label.getLocalBounds();
        label.setPosition({bounds.position.x + (bounds.size.x - textBounds.size.x) / 2.f - textBounds.position.x,
                           bounds.position.y + (bounds.size.y - textBounds.size.y) / 2.f - 4.f});
        window.draw(label);
    }

    // Draw the task list with selection highlight and completion styling
    for (std::size_t i = 0; i < taskTexts.size(); ++i) {
        const float rowY = kListTop + static_cast<float>(i) * kTaskRowHeight;

        if (static_cast<int>(i) == selectedIndex) {
            sf::RectangleShape highlight({kListWidth - 10.f, kTaskRowHeight - 8.f});
            highlight.setPosition({kListLeft + 5.f, rowY + 4.f});
            highlight.setFillColor(sf::Color(60, 80, 120));
            window.draw(highlight);
        }

        sf::Text& text = taskTexts[i];
        if (i < tasks.size() && tasks[i].getIsCompleted()) {
            text.setFillColor(sf::Color(140, 140, 140));
        } else if (static_cast<int>(i) == selectedIndex) {
            text.setFillColor(sf::Color::White);
        } else {
            text.setFillColor(sf::Color(220, 220, 230));
        }

        text.setPosition({kListLeft + 12.f, rowY + 8.f});
        window.draw(text);
    }

    // Draw the status message at the bottom of the window
    window.draw(statusText);

    // Present the rendered frame
    window.display();
}

// Refreshes task list text objects from the task manager
void MainWindow::updateDisplay() {
    const std::vector<Task> tasks = manager.getTaskList();
    taskTexts.clear();
    taskTexts.reserve(tasks.size());

    for (const Task& task : tasks) {
        sf::Text text(font, task.display(), 14);
        text.setFillColor(task.getIsCompleted() ? sf::Color(140, 140, 140) : sf::Color::White);
        taskTexts.push_back(std::move(text));
    }

    if (selectedIndex >= static_cast<int>(tasks.size())) {
        selectedIndex = -1;
    }
}
