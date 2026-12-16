# Smart Study Time Optimizer

A beginner-friendly C++ console application that helps students organize tasks, plan study time and track focused study sessions.

## Features

- Add and save study tasks.
- View pending and completed tasks.
- Generate a study plan based on difficulty and deadline.
- Mark tasks as complete.
- Delete tasks.
- Run a focus countdown timer.
- Track completed focus sessions and total study time.

## Technology

- C++17
- Standard C++ library
- File handling with \`fstream\`
- Local text files for data storage

No Qt, database, internet connection or external library is required.

## Project structure

\`\`\`
Smart-Study-Time-Optimizer/
├── .vscode/
│   ├── launch.json
│   └── tasks.json
├── scripts/
│   └── build.ps1
├── main.cpp
├── README.md
└── .gitignore
\`\`\`

The program creates \`tasks.txt\` and \`progress.txt\` in the folder from which it is run.

## Build and run in VS Code

Requirements:
- Windows
- Visual Studio 2022 C++ Build Tools
- VS Code with the C/C++ extension

1. Open the project folder in VS Code.
2. Press **Ctrl+Shift+B** to build the program.
3. Run the generated program:

\`\`\`powershell
.\\study.exe
\`\`\`

You can also build directly from the project folder:

\`\`\`powershell
.\\scripts\\build.ps1
\`\`\`

## How the study plan works

Each pending task receives a priority score:

- Start with the task difficulty (1 to 5).
- Add 3 points if its deadline is within 2 days.
- Add 2 points if its deadline is within 7 days.
- Otherwise, add 1 point.

The available study hours are divided between pending tasks according to their priority scores. The task with the highest score is recommended first.

## Data storage

- \`tasks.txt\` stores task names, difficulty, days remaining and completion status.
- \`progress.txt\` stores the duration of each completed focus session.

Both files are created automatically. Keep them in the project folder to retain your data.

## Project scope

This version is intentionally console-based and uses basic C++ concepts. A desktop GUI, Qt, cloud services and AI features are not part of the current version.
