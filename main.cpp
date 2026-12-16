#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <chrono>
#include <thread>

using namespace std;

struct Task {
    string subject;
    int difficulty;
    int daysLeft;
    bool completed;
};

int readNumber(string message, int minimum, int maximum) {
    int number;

    while (true) {
        cout << message;
        if (cin >> number && number >= minimum && number <= maximum) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return number;
        }

        cout << "Please enter a number between " << minimum << " and " << maximum << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

vector<Task> loadTasks() {
    vector<Task> tasks;
    ifstream file("tasks.txt");
    Task task;
    int completed;

    while (getline(file, task.subject, '|')) {
        if (file >> task.difficulty) {
            file.ignore(1, '|');
            if (file >> task.daysLeft) {
                file.ignore(1, '|');
                if (file >> completed) {
                    file.ignore(numeric_limits<streamsize>::max(), '\n');
                    task.completed = completed == 1;
                    tasks.push_back(task);
                }
            }
        }
    }

    return tasks;
}

void saveTasks(const vector<Task>& tasks) {
    ofstream file("tasks.txt");

    for (const Task& task : tasks) {
        file << task.subject << "|" << task.difficulty << "|"
             << task.daysLeft << "|" << task.completed << "\n";
    }
}

int getPriority(const Task& task) {
    int priority = task.difficulty;

    if (task.daysLeft <= 2) {
        priority += 3;
    }
    else if (task.daysLeft <= 7) {
        priority += 2;
    }
    else {
        priority += 1;
    }

    return priority;
}

void addTask(vector<Task>& tasks) {
    Task task;

    cout << "Enter subject or task name: ";
    getline(cin, task.subject);

    if (task.subject.empty() || task.subject.find('|') != string::npos) {
        cout << "Task name cannot be empty or contain |.\n";
        return;
    }

    task.difficulty = readNumber("Difficulty (1-5): ", 1, 5);
    task.daysLeft = readNumber("Days until deadline (0 if due today): ", 0, 3650);
    task.completed = false;

    tasks.push_back(task);
    saveTasks(tasks);
    cout << "Task added successfully.\n";
}

void viewTasks(const vector<Task>& tasks) {
    if (tasks.empty()) {
        cout << "No tasks found. Add a task first.\n";
        return;
    }

    cout << "\n--- Your Tasks ---\n";
    for (int i = 0; i < static_cast<int>(tasks.size()); i++) {
        cout << i + 1 << ". " << tasks[i].subject
             << " | Difficulty: " << tasks[i].difficulty
             << " | Days left: " << tasks[i].daysLeft
             << " | Status: " << (tasks[i].completed ? "Completed" : "Pending") << "\n";
    }
}

void generateStudyPlan(const vector<Task>& tasks) {
    int totalPriority = 0;
    int activeTasks = 0;

    for (const Task& task : tasks) {
        if (!task.completed) {
            totalPriority += getPriority(task);
            activeTasks++;
        }
    }

    if (activeTasks == 0) {
        cout << "There are no pending tasks.\n";
        return;
    }

    int hours = readNumber("Available study hours today (1-24): ", 1, 24);
    int highestIndex = -1;

    cout << "\n--- Recommended Study Plan ---\n";
    cout << fixed << setprecision(2);

    for (int i = 0; i < static_cast<int>(tasks.size()); i++) {
        if (!tasks[i].completed) {
            int priority = getPriority(tasks[i]);
            double allocatedHours = static_cast<double>(hours * priority) / totalPriority;

            cout << "\nTask: " << tasks[i].subject;
            cout << "\nPriority score: " << priority;
            cout << "\nRecommended time: " << allocatedHours << " hours\n";

            if (highestIndex == -1 || priority > getPriority(tasks[highestIndex])) {
                highestIndex = i;
            }
        }
    }

    cout << "\nStart with: " << tasks[highestIndex].subject << "\n";
}

void markTaskComplete(vector<Task>& tasks) {
    viewTasks(tasks);
    if (tasks.empty()) return;

    int number = readNumber("Enter task number to mark complete: ", 1, static_cast<int>(tasks.size()));
    tasks[number - 1].completed = true;
    saveTasks(tasks);
    cout << "Task marked as completed.\n";
}

void deleteTask(vector<Task>& tasks) {
    viewTasks(tasks);
    if (tasks.empty()) return;

    int number = readNumber("Enter task number to delete: ", 1, static_cast<int>(tasks.size()));
    tasks.erase(tasks.begin() + number - 1);
    saveTasks(tasks);
    cout << "Task deleted.\n";
}

void startFocusTimer() {
    int minutes = readNumber("Enter focus time in minutes (1-180): ", 1, 180);
    int totalSeconds = minutes * 60;

    cout << "Focus session started. Press Ctrl+C to stop.\n";

    for (int remaining = totalSeconds; remaining > 0; remaining--) {
        cout << "Time remaining: " << remaining / 60 << ":"
             << setw(2) << setfill('0') << remaining % 60 << "   " << flush;
        this_thread::sleep_for(chrono::seconds(1));
        cout << "\r";
    }

    cout << "\nFocus session completed.\n";
    ofstream file("progress.txt", ios::app);
    file << minutes << "\n";
}

void showProgress() {
    ifstream file("progress.txt");
    int minutes;
    int totalMinutes = 0;
    int sessions = 0;

    while (file >> minutes) {
        totalMinutes += minutes;
        sessions++;
    }

    cout << "\n--- Study Progress ---\n";
    cout << "Completed focus sessions: " << sessions << "\n";
    cout << "Total focused study time: " << totalMinutes / 60 << " hours and "
         << totalMinutes % 60 << " minutes\n";
}

int main() {
    vector<Task> tasks = loadTasks();
    int choice;

    do {
        cout << "\n===== SMART STUDY TIME OPTIMIZER =====\n";
        cout << "1. Add task\n";
        cout << "2. View tasks\n";
        cout << "3. Generate study plan\n";
        cout << "4. Mark task as complete\n";
        cout << "5. Delete task\n";
        cout << "6. Start focus timer\n";
        cout << "7. View study progress\n";
        cout << "0. Exit\n";

        choice = readNumber("Choose an option: ", 0, 7);

        switch (choice) {
            case 1: addTask(tasks); break;
            case 2: viewTasks(tasks); break;
            case 3: generateStudyPlan(tasks); break;
            case 4: markTaskComplete(tasks); break;
            case 5: deleteTask(tasks); break;
            case 6: startFocusTimer(); break;
            case 7: showProgress(); break;
            case 0: cout << "Your data is saved. Goodbye.\n"; break;
        }
    } while (choice != 0);

    return 0;
}
