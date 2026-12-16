#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <chrono>
#include <thread>
#include <sstream>
#include <algorithm>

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

        cout << "Please enter a valid number (" << minimum << "-" << maximum << ").\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

bool saveTasks(const vector<Task>& tasks) {
    ofstream file("tasks.txt");

    if (!file) return false;

    for (const Task& task : tasks) {
        file << task.subject << "|" << task.difficulty << "|"
             << task.daysLeft << "|" << task.completed << "\n";
    }

    return file.good();
}

vector<Task> loadTasks() {
    vector<Task> tasks;
    ifstream file("tasks.txt");
    string line;

    while (getline(file, line)) {
        stringstream row(line);
        Task task;
        int completed;

        if (getline(row, task.subject, '|') && row >> task.difficulty) {
            row.ignore(1, '|');

            if (row >> task.daysLeft) {
                row.ignore(1, '|');

                if (row >> completed) {
                    if (!task.subject.empty() &&
                        task.difficulty >= 1 && task.difficulty <= 5 &&
                        task.daysLeft >= 0 && task.daysLeft <= 3650 &&
                        (completed == 0 || completed == 1)) {
                        task.completed = completed == 1;
                        tasks.push_back(task);
                    }
                }
            }
        }
    }

    return tasks;
}

int getPriority(const Task& task) {
    int urgency;

    if (task.daysLeft <= 1) urgency = 5;
    else if (task.daysLeft <= 3) urgency = 4;
    else if (task.daysLeft <= 7) urgency = 3;
    else if (task.daysLeft <= 14) urgency = 2;
    else urgency = 1;

    return task.difficulty + urgency;
}

void viewTasks(const vector<Task>& tasks) {
    if (tasks.empty()) {
        cout << "\nNo tasks found. Add a task first.\n";
        return;
    }

    cout << "\n--- YOUR TASKS ---\n";

    for (int i = 0; i < static_cast<int>(tasks.size()); i++) {
        cout << i + 1 << ". " << tasks[i].subject
             << " | Difficulty: " << tasks[i].difficulty
             << " | Days left: " << tasks[i].daysLeft
             << " | Priority: " << getPriority(tasks[i])
             << " | Status: " << (tasks[i].completed ? "Completed" : "Pending") << "\n";
    }
}

void addTask(vector<Task>& tasks) {
    Task task;

    cout << "Enter subject or task name: ";
    getline(cin, task.subject);

    if (task.subject.empty() || task.subject.find('|') != string::npos) {
        cout << "Task name cannot be empty or contain the | symbol.\n";
        return;
    }

    task.difficulty = readNumber("Difficulty (1-5): ", 1, 5);
    task.daysLeft = readNumber("Days until deadline (0 if due today): ", 0, 3650);
    task.completed = false;

    tasks.push_back(task);

    if (saveTasks(tasks)) cout << "Task added and saved successfully.\n";
    else cout << "Task added, but the file could not be saved.\n";
}

void editTask(vector<Task>& tasks) {
    viewTasks(tasks);
    if (tasks.empty()) return;

    int number = readNumber("Enter task number to edit: ", 1, static_cast<int>(tasks.size()));
    Task& task = tasks[number - 1];

    cout << "Enter new task name: ";
    string newSubject;
    getline(cin, newSubject);

    if (newSubject.empty() || newSubject.find('|') != string::npos) {
        cout << "Invalid task name. The task was not changed.\n";
        return;
    }

    int newDifficulty = readNumber("New difficulty (1-5): ", 1, 5);
    int newDaysLeft = readNumber("New days until deadline (0 if due today): ", 0, 3650);

    task.subject = newSubject;
    task.difficulty = newDifficulty;
    task.daysLeft = newDaysLeft;

    if (saveTasks(tasks)) cout << "Task updated successfully.\n";
    else cout << "Task updated, but the file could not be saved.\n";
}

void generateStudyPlan(const vector<Task>& tasks) {
    vector<int> order;
    int totalPriority = 0;

    for (int i = 0; i < static_cast<int>(tasks.size()); i++) {
        if (!tasks[i].completed) {
            order.push_back(i);
            totalPriority += getPriority(tasks[i]);
        }
    }

    if (order.empty()) {
        cout << "\nThere are no pending tasks. Add a task to create a study plan.\n";
        return;
    }

    sort(order.begin(), order.end(), [&tasks](int a, int b) {
        int priorityA = getPriority(tasks[a]);
        int priorityB = getPriority(tasks[b]);

        if (priorityA == priorityB) return tasks[a].daysLeft < tasks[b].daysLeft;
        return priorityA > priorityB;
    });

    int hours = readNumber("Available study hours today (1-24): ", 1, 24);
    int availableMinutes = hours * 60;
    int allocatedMinutes = 0;
    vector<int> timeSlots;

    for (int index : order) {
        int minutes = availableMinutes * getPriority(tasks[index]) / totalPriority;
        timeSlots.push_back(minutes);
        allocatedMinutes += minutes;
    }

    timeSlots[0] += availableMinutes - allocatedMinutes;

    cout << "\n--- YOUR RECOMMENDED STUDY PLAN ---\n";
    cout << "Available time: " << hours << " hours\n";

    for (int i = 0; i < static_cast<int>(order.size()); i++) {
        int index = order[i];
        int minutes = timeSlots[i];

        cout << "\n" << i + 1 << ". " << tasks[index].subject;
        cout << "\n   Priority score: " << getPriority(tasks[index]);
        cout << "\n   Difficulty: " << tasks[index].difficulty << "/5";
        cout << "\n   Days until deadline: " << tasks[index].daysLeft;
        cout << "\n   Recommended time: " << minutes / 60 << " hours "
             << minutes % 60 << " minutes\n";
    }

    cout << "\nStart with: " << tasks[order[0]].subject << "\n";
}

void markTaskComplete(vector<Task>& tasks) {
    viewTasks(tasks);
    if (tasks.empty()) return;

    int number = readNumber("Enter task number to mark complete: ", 1, static_cast<int>(tasks.size()));
    tasks[number - 1].completed = true;

    if (saveTasks(tasks)) cout << "Task marked as completed.\n";
    else cout << "Status changed, but the file could not be saved.\n";
}

void deleteTask(vector<Task>& tasks) {
    viewTasks(tasks);
    if (tasks.empty()) return;

    int number = readNumber("Enter task number to delete: ", 1, static_cast<int>(tasks.size()));
    tasks.erase(tasks.begin() + number - 1);

    if (saveTasks(tasks)) cout << "Task deleted successfully.\n";
    else cout << "Task deleted, but the file could not be saved.\n";
}

void startFocusTimer() {
    int minutes = readNumber("Enter focus time in minutes (1-180): ", 1, 180);
    int totalSeconds = minutes * 60;

    cout << "\nFocus session started. Keep this window open.\n";

    for (int remaining = totalSeconds; remaining > 0; remaining--) {
        cout << "Time remaining: " << remaining / 60 << ":"
             << setw(2) << setfill('0') << remaining % 60 << "   " << flush;
        this_thread::sleep_for(chrono::seconds(1));
        cout << "\r";
    }

    cout << "\nFocus session completed.\n";

    ofstream file("progress.txt", ios::app);

    if (file) {
        file << minutes << "\n";
        cout << "Study session saved to progress.\n";
    }
    else {
        cout << "Could not save this study session.\n";
    }
}

void showProgress() {
    ifstream file("progress.txt");
    int minutes;
    int totalMinutes = 0;
    int sessions = 0;

    while (file >> minutes) {
        if (minutes > 0) {
            totalMinutes += minutes;
            sessions++;
        }
    }

    cout << "\n--- YOUR STUDY PROGRESS ---\n";
    cout << "Completed focus sessions: " << sessions << "\n";
    cout << "Total focused study time: " << totalMinutes / 60
         << " hours and " << totalMinutes % 60 << " minutes\n";
}

int main() {
    vector<Task> tasks = loadTasks();
    int choice;

    cout << "Welcome to Smart Study Time Optimizer!\n";
    cout << tasks.size() << " saved task(s) loaded.\n";

    do {
        cout << "\n========== MAIN MENU ==========\n";
        cout << "1. Add task\n";
        cout << "2. View tasks\n";
        cout << "3. Edit task\n";
        cout << "4. Generate study plan\n";
        cout << "5. Mark task as complete\n";
        cout << "6. Delete task\n";
        cout << "7. Start focus timer\n";
        cout << "8. View study progress\n";
        cout << "0. Exit\n";

        choice = readNumber("Choose an option: ", 0, 8);

        switch (choice) {
            case 1: addTask(tasks); break;
            case 2: viewTasks(tasks); break;
            case 3: editTask(tasks); break;
            case 4: generateStudyPlan(tasks); break;
            case 5: markTaskComplete(tasks); break;
            case 6: deleteTask(tasks); break;
            case 7: startFocusTimer(); break;
            case 8: showProgress(); break;
            case 0: cout << "Your data is saved. Goodbye!\n"; break;
        }
    } while (choice != 0);

    return 0;
}
