# Smart Study Time Optimizer

A beginner-friendly C++17 console application that helps students organize tasks, plan study time, run focus sessions, and review their study progress.

## Features

- Add tasks with a task name, subject, difficulty, and optional deadline.
- View, edit, mark complete or pending, and delete tasks.
- Generate a daily study plan using task difficulty and deadline urgency.
- Start a focus timer for a selected task or for general study.
- Stop a running timer with Ctrl+C on Windows. Interrupted sessions are not saved.
- Review total, daily, and rolling seven-day focused time, average session length, and subject-wise progress.
- Export a plain-text progress report to `progress_report.txt` from the main menu.
- Store tasks and completed focus sessions locally in text files.

## How task priority works

Each pending task receives a priority score:

- Difficulty contributes 1 to 5 points.
- Deadline urgency contributes 1 to 5 points.
- Tasks with closer deadlines receive more urgency points.

The study planner sorts tasks by priority and allocates time according to priority. It limits each task to two hours and shows any time that cannot be allocated. A 10-minute break is suggested between tasks.

## Requirements

- A C++17-compatible compiler.
- Windows, Linux, or another environment that supports the standard C++17 library.

## Compile

### Windows (MSYS2 UCRT64)

Open PowerShell in the project folder:

```powershell
$env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o study.exe
```

### Linux

Open a terminal in the project folder:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o study
```

## Run

Windows:

```powershell
.\study.exe
```

Linux:

```bash
./study
```

On Windows, the application opens its own console window. During a focus session, press **Ctrl+C** to stop the timer and return to the menu. Only completed focus sessions are added to study progress.

## Local data files

The application creates these files in its working directory:

- `tasks.txt` — saved tasks, including their difficulty, deadline, and completion status.
- `progress.txt` — completed focus sessions, stored with the date, duration, and subject. Older records without dates remain readable.

Both files are plain text. They are ignored by Git so personal study data is not uploaded to the repository. The application also supports loading the earlier four-field task format.
