# Smart Study Time Optimizer

A beginner-friendly C++17 console application that helps students organize tasks, plan study time, run focus sessions, and review their study progress. An optional Python helper monitors Bahria LMS assignments and sends desktop reminders.

## Features

- Add tasks with a task name, subject, difficulty, and optional deadline.
- View, edit, mark complete or pending, and delete tasks.
- Generate a daily study plan using task difficulty and deadline urgency.
- Start a focus timer for a selected task or for general study.
- Stop a running timer with Ctrl+C on Windows. Interrupted sessions are not saved.
- Review total, daily, and rolling seven-day focused time, average session length, and subject-wise progress.
- Export a plain-text progress report to progress_report.txt from the main menu.
- Store tasks and completed focus sessions locally in text files.
- **Bahria portal watcher (optional):** checks LMS assignments, detects new work, and sends desktop notifications for new assignments and approaching deadlines.

## Bahria portal reminders

See [PORTAL_WATCHER.md](PORTAL_WATCHER.md) for setup and usage. The watcher opens a visible browser, lets you sign in manually through Bahria CMS, and checks the LMS assignment page. It does not store your password or upload your portal data.

## How task priority works

Each pending task receives a priority score:

- Difficulty contributes 1 to 5 points.
- Deadline urgency contributes 1 to 5 points.
- Tasks with closer deadlines receive more urgency points.

The study planner sorts tasks by priority and allocates time according to priority. It limits each task to two hours and shows any time that cannot be allocated. A 10-minute break is suggested between tasks.

## Requirements

- A C++17-compatible compiler.
- Windows, Linux, or another environment that supports the standard C++17 library.
- Python 3.9+ and Chrome or Edge only if you want to use the optional portal watcher.

## Compile

### Windows (MSYS2 UCRT64)

Open PowerShell in the project folder:

    $env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
    g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o study.exe

### Linux

    g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o study

## Run

Windows: .\study.exe

Linux: ./study

On Windows, the application opens its own console window. During a focus session, press Ctrl+C to stop the timer and return to the menu. Only completed focus sessions are added to study progress.

## Local data files

- tasks.txt — saved tasks, including difficulty, deadline, and completion status.
- progress.txt — completed focus sessions, stored with date, duration, and subject. Older records without dates remain readable.
- portal_assignments.json — local assignment history used by the optional portal watcher.

Personal data files are ignored by Git. The application also supports loading the earlier four-field task format.
