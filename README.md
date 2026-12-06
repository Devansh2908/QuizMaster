# QuizMaster - Interactive Quiz Application in C

A terminal-based quiz game written in C. Choose a category, answer five multiple-choice questions, and get your score, percentage and a performance remark.

Developed as a CCA mini-project for first-year B.E (AIML).

## Features

- Welcome screen and main menu
- Three categories: C Programming, General Knowledge, Science
- 5 multiple-choice questions per category (options A, B, C, D)
- 1 mark for each correct answer
- Instant feedback: correct or incorrect (with the right answer shown)
- Final score out of 5, percentage and performance message
- Play again or return to the main menu
- Previous score is remembered while the program is running
- Input validation for menu choices and answers (lowercase answers accepted)

## Concepts Used

- Variables and data types
- `printf()` and `scanf()`
- `if-else` and `switch`
- Loops (`for`, `while`, `do-while`)
- Arrays (including 2D and 3D arrays) and strings
- Functions
- Preprocessor directives (`#include`, `#define`)

## Requirements

- A C compiler such as GCC (MinGW / MSYS2 on Windows)
- Any terminal (VS Code terminal, Command Prompt, PowerShell)

## How to Compile and Run

```
gcc -Wall quizmaster.c -o quizmaster.exe
.\quizmaster.exe
```

On Command Prompt use `quizmaster.exe` instead of `.\quizmaster.exe`.

Run it in a real terminal. Some "Run" buttons in editors use an output panel that cannot take keyboard input.

## How to Play

1. Choose **1. Start Quiz** from the main menu.
2. Enter your name (one word).
3. Pick a category.
4. Type A, B, C or D for each question and press Enter.
5. See your result, then play again or return to the menu.

## Project Structure

```
QuizMaster/
├── quizmaster.c   # complete source code
├── README.md      # project description
└── .gitignore     # ignores compiled .exe files
```

## Possible Improvements

- Save scores permanently in a file
- Shuffle the questions
- Add a timer for each question
- Add more categories and difficulty levels

## Author

Devansh

B.E AIML, BMSIT