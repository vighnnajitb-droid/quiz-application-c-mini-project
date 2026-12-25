# Quiz Application using Arrays, Strings and File Handling

C programming mini project for **26GE005 Problem Solving Using C** (Modules 1 and 2), Bannari Amman Institute of Technology.

## Description
A menu-driven console quiz. Students answer multiple-choice questions, the program calculates the score and percentage, and results are saved in a file. New questions can be added from the menu.

## Objectives
- Build a menu-driven quiz application in C.
- Check answers automatically and calculate score and percentage.
- Store questions and results permanently using file handling.
- Handle invalid input, empty files and file errors.

## Features
- Start a quiz with four options (A-D) per question and instant feedback
- View previous results
- Add questions (admin option, no password)
- Input validation for menu choices, answers and names
- Creates `questions.dat` with 5 sample questions if it is missing

## C concepts used
One-dimensional and two-dimensional character arrays, strings, loops, if and switch statements, functions and prototypes, structures, pointers and file handling.

## Software requirements
- GCC (MinGW on Windows)
- Windows, Linux or macOS
- Any text editor or IDE

## Compilation
```
gcc -std=c99 -Wall -Wextra quiz.c -o quiz
```

## Execution
Run from the project folder:

| System | Command |
|---|---|
| Windows PowerShell | `.\quiz.exe` |
| Windows Command Prompt | `quiz.exe` |
| Linux / macOS | `./quiz` |

## Data files
Both are plain text despite the `.dat` extension.
- `questions.dat`: six lines per question (question, options A-D, correct letter)
- `results.dat`: `name|score|total|percentage`. It holds one sample attempt; delete it to start fresh.

## Sample output
```
========== RESULT ==========
Name       : Anu
Score      : 4 / 5
Percentage : 80.00%
Your answers: B A C A B
============================
Result saved.
```

## Screenshots
Captured from the program running in a Linux terminal.

### Main menu
![Main menu](screenshots/main-menu.png)

### Quiz execution
![Quiz execution](screenshots/quiz-execution.png)

### Final result
![Final result](screenshots/final-result.png)

### Previous results
![Previous results](screenshots/previous-results.png)

## Team members
| Name | Register number |
|---|---|
| [Student name 1] | [Register no. 1] |
| [Student name 2] | [Register no. 2] |
| [Student name 3] | [Register no. 3] |

## Repository information
- Repository: https://github.com/vighnnajitb-droid/quiz-application-c-mini-project
- Visibility: public
- Main source file: `quiz.c`
