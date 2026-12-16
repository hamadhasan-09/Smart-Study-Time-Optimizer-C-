# Smart Study Time Optimizer

A beginner-friendly C++ console application that helps students organize tasks, plan study time and track focused study sessions.

## Features

- Add, view, edit and delete study tasks.
- Mark tasks as completed.
- Generate a study plan using task difficulty and deadline urgency.
- Sort pending tasks by priority.
- Allocate available study time in hours and minutes.
- Run a focus countdown timer.
- Track completed focus sessions and total study time.
- Save tasks and progress locally using text files.

## Technology

- C++17
- Standard C++ library
- Vectors, structures and functions
- File handling with `fstream`
- Local text files for data storage

No Qt, database, internet connection or external library is required.

## Project structure

```
Smart-Study-Time-Optimizer/
├── .vscode/
│   ├── launch.json
│   └── tasks.json
├── scripts/
│   └── build.ps1
├── main.cpp
├── README.md
└── .gitignore
```

The program creates `tasks.txt` and `progress.txt` in the folder from which it is run.

## Build and run in VS Code

Requirements:
- Windows
- Visual Studio 2022 C++ Build Tools
- VS Code with the C/C++ extension

1. Open the project folder in VS Code.
2. Press **Ctrl+Shift+B** to build the program.
3. Run the generated program:

```powershell
.\study.exe
```

You can also build directly from the project folder:

```powershell
.\scripts\build.ps1
```

## Study plan calculation

Each pending task receives a priority score:

| Days until deadline | Urgency points |
|---|---:|
| 0-1 days | 5 |
| 2-3 days | 4 |
| 4-7 days | 3 |
| 8-14 days | 2 |
| More than 14 days | 1 |

**Priority score = Difficulty + Urgency**

The program sorts pending tasks from highest to lowest priority. It then divides the available study minutes between them according to their priority scores. Completed tasks are not included.

## Data storage

- `tasks.txt` stores task names, difficulty, days remaining and completion status.
- `progress.txt` stores the duration of each completed focus session.

Both files are created automatically. Keep them in the project folder to retain your data.

## Project scope

This version is intentionally console-based and uses basic C++ concepts. A desktop GUI, Qt, cloud services and AI features are not part of the current version.
