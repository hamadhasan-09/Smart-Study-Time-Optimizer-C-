# Smart Study Time Optimizer

A simple C++17 console application for managing study tasks, creating a priority-based study plan, running a focus timer, and tracking completed study sessions.

## Features

- Add tasks with a separate task name and subject.
- Set task difficulty from 1 to 5.
- Add an optional deadline using a Yes/No question.
- View, edit, complete, and delete tasks.
- Generate a study plan based on task priority.
- Run a focus timer.
- View total study time and time spent on each subject.
- Save tasks and study sessions in local text files.

## Compile

Install a C++17 compiler. For MSYS2 UCRT64, open PowerShell in this folder and run:

```powershell
$env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
g++ -std=c++17 main.cpp -o study.exe
```

## Run

```powershell
.\study.exe
```

On Windows, the program opens its own console window. While a focus timer is running, press **Ctrl+C** to stop the timer and return to the main menu. An interrupted timer session is not counted in study progress; only completed sessions are saved.

## Data files

The program creates these files in its working folder when needed:

- `tasks.txt` — saved tasks.
- `progress.txt` — completed focus sessions.
