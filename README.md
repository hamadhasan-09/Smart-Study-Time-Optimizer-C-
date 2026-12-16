# Smart Study Time Optimizer

A simple C++ console program that helps students manage tasks, plan study time and record focus sessions.

## Features

- Add, view, edit and delete tasks.
- Mark tasks as completed or pending.
- Set task priority using difficulty and deadline.
- Generate a daily study plan.
- Run a focus timer.
- View study time by subject.
- Save tasks and sessions in text files.

## Build and run

Open the project in the VS Code terminal for Visual Studio 2022 and run:

```powershell
cl /EHsc /std:c++17 main.cpp /Fe:study.exe
.\study.exe
```

## Data files

The program creates these files automatically:

- `tasks.txt` stores tasks.
- `progress.txt` stores completed focus sessions.

Keep these files to retain your saved data.
