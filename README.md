# Smart Study Time Optimizer

A local Windows desktop study planner built with C++17 and Qt 6 Widgets.

The **desktop application is the main project**. The older console prototype is archived under `legacy/console/`.

## Features

- Dashboard with a recommended task and daily study plan.
- Study-time allocation based on task priority and deadline urgency.
- Add, edit, delete and complete tasks.
- Optional task deadlines.
- Focus timer with start, pause, resume and reset.
- Desktop reminders while the application is running.
- Progress history for completed focus sessions.
- Local TXT-file storage for tasks, progress and settings.

## Project structure

```
.
├── .github/workflows/       # GitHub Actions build and test workflow
├── .vscode/                 # VS Code build and debug settings
├── legacy/console/          # Archived beginner-level console prototype
├── scripts/                 # Desktop build and packaging script
├── src/                     # Main desktop application source code
├── tests/                   # Automated tests
├── CMakeLists.txt           # Main CMake build configuration
└── README.md
```

### Main code files

- `src/main.cpp` — application entry point and visual theme.
- `src/mainwindow.cpp` — dashboard, task management, focus timer, progress and settings.
- `src/studyplanner.cpp` — priority and deadline-based study-time allocation.
- `src/taskstorage.cpp` — local task, progress and settings storage.
- `src/taskdialog.cpp` — add-task and edit-task dialog.

The `tests/` folder contains test code; it is not part of the normal application interface.

## Requirements

- Windows
- Visual Studio 2022 C++ Build Tools
- CMake
- Ninja
- Qt 6 for the MSVC 2022 64-bit kit

## Build and run in VS Code

1. Open the repository's root folder in VS Code.
2. Press **Ctrl+Shift+B**.
3. The build script configures the project, compiles it, runs the automated tests and creates a portable Windows package.
4. Run the application from `build/SmartStudyTimeOptimizer.exe`, or use the portable version at `dist/SmartStudyTimeOptimizer/SmartStudyTimeOptimizer.exe`.

The script looks for Qt at `C:\\Qt\\6.12.0\\msvc2022_64` by default. To specify another Qt kit, run:

```powershell
.\scripts\build-desktop-app.ps1 -QtPath "C:\Your\Qt\Version\msvc2022_64"
```

## Automated tests

The build runs four test groups:

- Study planner calculations.
- Task and settings storage.
- Task dialog input validation.
- Main window smoke test.

To run the tests manually after building:

```powershell
ctest --test-dir build --output-on-failure
```

## Local data and privacy

The application stores `tasks.txt`, `progress.txt` and `settings.txt` beside the running executable. It does not require SQLite, a cloud database, an API key or an AI model. Keep these files to preserve the corresponding data.

Daily reminders and deadline alerts work while the desktop application is open.

## Project scope

This is a straightforward university C++ project. AI features, accounts, cloud storage, app blocking and complex analytics are outside the current scope.
