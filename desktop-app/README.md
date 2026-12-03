# Smart Study Time Optimizer — Desktop App

The desktop version is the main project. It is a local Windows application built with C++ and Qt Widgets.

## Features

- **Dashboard:** shows the next task to focus on and today's suggested study plan.
- **Study-time allocation:** divides the available daily study time across unfinished tasks.
- **Priority and deadline rules:** High, Medium and Low priorities are combined with deadline urgency.
- **Task management:** add, edit, delete and complete tasks.
- **Optional deadline:** choose Yes or No. The date and time controls appear only when Yes is selected.
- **Focus timer:** start, pause, resume and reset a timer for a selected task.
- **Desktop reminders:** daily study-plan reminder and deadline alerts while the application is running.
- **Progress:** saves completed focus sessions and shows completed tasks, pending tasks and total focus time.
- **Settings:** change the focus-session length, daily study hours, notification setting and daily reminder time.

## Study-plan calculation

Each unfinished task starts with a score:

- High priority: 3
- Medium priority: 2
- Low priority: 1

Deadline urgency is added to that score:

- Overdue: +4
- Due within 24 hours: +3
- Due within 3 days: +2
- Due later than 3 days: +1

The application shares the available daily study minutes between unfinished tasks in proportion to their scores. The minutes allocated across all tasks add up to the daily study time selected in Settings.

This is a simple rule-based calculation. It does not use an AI model or an online service.

## Technology

- C++17
- Qt 6 Widgets
- C++ file handling using ifstream and ofstream
- Local TXT files; no SQLite or cloud database

## Build in VS Code on Windows

The repository includes a VS Code build task. Open the repository's main folder and press **Ctrl+Shift+B**. GitHub Actions also uploads a portable Windows ZIP after a successful build.

Requirements:
- Visual Studio 2022 C++ Build Tools
- CMake
- Ninja
- Qt 6 for the MSVC 2022 64-bit kit

The build script looks for Qt at C:\Qt\6.12.0\msvc2022_64. To use a different folder, run:

    .\scripts\build-desktop-app.ps1 -QtPath "C:\Your\Qt\Version\msvc2022_64"

The script configures the desktop app, builds it, runs the study-planner tests and uses windeployqt to prepare a portable Windows folder. It creates dist\SmartStudyTimeOptimizer and SmartStudyTimeOptimizer-Windows.zip.

To run the portable version after building, use the folder below or extract SmartStudyTimeOptimizer-Windows.zip:

    .\dist\SmartStudyTimeOptimizer\SmartStudyTimeOptimizer.exe

To run the unbundled build manually:

    $env:PATH = "C:\Qt\6.12.0\msvc2022_64\bin;" + $env:PATH
    .\desktop-app\build\SmartStudyTimeOptimizer.exe

Use the Qt bin folder that matches your installed Qt kit. The portable folder includes the Qt runtime files and can be copied to another compatible Windows PC.

## Local data

The application stores these files beside the executable:

- tasks.txt — task names, subjects, priorities, deadlines and completion status.
- progress.txt — completed focus sessions.
- settings.txt — focus duration, daily hours and reminder preferences.

Keep these files to preserve your data. The application does not upload them.

## Reminder behavior

Daily reminders and deadline alerts are delivered through the Windows notification area when supported. They run only while the desktop application is open. Closing the app stops its reminders. The timer-completion message is also shown when a focus session finishes.

## Project boundaries

This version is designed as a straightforward university C++ project. It uses local files and simple priority rules. AI features, account systems, cloud storage, application blocking and complex analytics are outside the current scope.
