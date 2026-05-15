#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "TaskManager.h"

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Text.hpp>

#include <string>
#include <vector>

class MainWindow {
private:
    sf::RenderWindow window;
    TaskManager manager;
    sf::Font font;
    std::vector<sf::Text> taskTexts;
    sf::Text statusText;
    std::string inputName;
    std::string inputClass;
    std::string inputDueDate;
    std::string inputPriority;
    int selectedIndex;
    int activeField;

    // Processes keyboard, mouse, and window events each frame
    void handleEvents();

    // Draws the window contents each frame
    void render();

    // Refreshes task list text objects and related UI state from the task manager
    void updateDisplay();

public:
    // Creates the 900x700 Homework Tracker window and initializes UI state
    MainWindow();

    // Runs the main application loop until the window is closed
    void run();
};

#endif // MAINWINDOW_H
