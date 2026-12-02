# Smart Study Time Optimizer

A C++ study-planning project. The **Qt desktop application** is the main version; the original beginner-level console program is kept in the repository root as an early implementation.

## Desktop application

Open the repository folder in VS Code and press **Ctrl+Shift+B** to build, test and package the Qt desktop app.

The app includes:
- A dashboard with today's recommended tasks.
- Daily study-hour allocation based on priority and deadlines.
- Add, edit, delete and complete task actions.
- Optional deadline selection.
- A focus timer with pause, resume and reset.
- Daily study-plan and approaching-deadline notifications while the app is running.
- Progress history for completed focus sessions.
- Local TXT-file storage for tasks, progress and settings.

See the desktop-app/README.md file for the complete feature description and setup instructions.

## Requirements for the desktop app

- Windows
- Visual Studio 2022 C++ Build Tools
- CMake and Ninja
- Qt 6 MSVC 2022 64-bit

The build script uses C:\Qt\6.12.0\msvc2022_64 by default. A different Qt location can be passed with -QtPath. It creates a portable application folder in dist\SmartStudyTimeOptimizer and a SmartStudyTimeOptimizer-Windows.zip package.

## Original console version

The main.cpp file contains the earlier console implementation. It accepts available study hours, subject difficulty and deadline distance, then divides the time using priority scores.

The console version remains in the repository and is not replaced by the desktop app.

## Storage and privacy

The desktop application uses tasks.txt, progress.txt and settings.txt beside its executable. It does not require SQLite, a cloud database, an API key or an AI model.
