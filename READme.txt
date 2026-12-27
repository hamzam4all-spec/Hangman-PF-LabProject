================================================================
HANGMAN GUI — PROGRAMMING FUNDAMENTALS (PF) LAB PROJECT
================================================================

PROJECT TITLE:
Hangman Game with Graphical User Interface (GUI)

LANGUAGE & FRAMEWORK:
C++ with Qt Widgets

GROUP MEMBERS:
1. Hamza Khalid     - 260201069
2. Abdullah Saghir  - 260201105
3. Abu Bakar        - 260201005

----------------------------------------------------------------
PROJECT DESCRIPTION
----------------------------------------------------------------
This project is a simple, event-driven GUI version of the classic
Hangman word-guessing game built using C++ and the Qt Widgets
framework. The application randomly selects a secret word from a
predefined list and challenges the player to guess it one letter
at a time using an on-screen A-Z button grid.

----------------------------------------------------------------
KEY FEATURES
----------------------------------------------------------------
- Single-File Implementation: All logic and UI are contained in
  a single, easy-to-read main.cpp file.
- Random Word Selection: Uses std::vector, std::string, and
  std::rand() to pick a secret word for each round.
- Interactive Keypad: 26 A-Z buttons arranged in a QGridLayout.
  Guessed letters are automatically disabled to prevent repeats.
- Live Status Display: Shows the current word progress with
  underscores, a remaining lives counter (6 lives), and 7
  ASCII-art gallows stages displayed in a QLabel.
- Win/Loss Detection: Alerts the player via a QMessageBox when
  they win or lose, then automatically resets the game.
- Manual Reset: Includes a Reset button to start a new round at
  any time.

----------------------------------------------------------------
HOW TO RUN
----------------------------------------------------------------
1. Open Qt Creator and create a new Qt Widgets Application.
2. Replace the generated main.cpp with the project's main.cpp.
3. Ensure the Widgets module is enabled (QT += widgets in qmake
   or Qt6::Widgets in CMake).
4. Build and run the application.
================================================================
