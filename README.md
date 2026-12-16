# Smart Study Time Optimizer

A simple C++ console program that helps students manage tasks, plan study time and record focus sessions.

## Features

- Add, view, edit and delete tasks.
- Mark tasks as completed or pending.
- Set task priority using difficulty and deadline.
- Generate a daily study plan.
- Run a focus timer.
- View total study time and time spent on each subject.
- Save tasks and sessions in text files.

## Requirements

- A C++17 compiler.

## Build and run

Open the project folder in the VS Code terminal and run:

```powershell
g++ -std=c++17 main.cpp -o study.exe
.\study.exe
```

## Data files

The program creates these files automatically in the folder where it runs:

- `tasks.txt` stores task information.
- `progress.txt` stores completed focus sessions.

Keep these files to retain your saved data.
