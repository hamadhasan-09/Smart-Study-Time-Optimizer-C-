#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <chrono>
#include <thread>

using namespace std;

struct Task {
    string subject;
    int difficulty;
    int daysLeft;
    bool completed;
};

struct SessionLog {
    int minutes;
    string subject;
};

struct SubjectSummary {
    string subject;
    int totalMinutes;
};

// -------------------- Input --------------------

int readInt(string prompt, int minimum, int maximum) {
    int value;

    while (true) {
        cout << prompt;

        if (cin >> value) {
            cin.ignore(10000, '\n');

            if (value >= minimum && value <= maximum) {
                return value;
            }
        } else {
            if (cin.eof()) return minimum;

            cin.clear();
            cin.ignore(10000, '\n');
        }

        cout << "Enter a number between " << minimum << " and " << maximum << ".\n";
    }
}

int readIntWithDefault(string prompt, int minimum, int maximum, int defaultValue) {
    string line;

    while (true) {
        cout << prompt;

        if (!getline(cin, line)) return defaultValue;
        if (line.empty()) return defaultValue;

        stringstream input(line);
        int value;
        char extra;

        if (input >> value && !(input >> extra) &&
            value >= minimum && value <= maximum) {
            return value;
        }

        cout << "Enter a number between " << minimum << " and " << maximum
             << ", or press Enter for " << defaultValue << ".\n";
    }
}

double readDouble(string prompt, double minimum, double maximum) {
    double value;

    while (true) {
        cout << prompt;

        if (cin >> value) {
            cin.ignore(10000, '\n');

            if (value >= minimum && value <= maximum) {
                return value;
            }
        } else {
            if (cin.eof()) return minimum;

            cin.clear();
            cin.ignore(10000, '\n');
        }

        cout << "Enter a number between " << minimum << " and " << maximum << ".\n";
    }
}

string formatTime(int totalMinutes) {
    int hours = totalMinutes / 60;
    int minutes = totalMinutes % 60;

    if (hours > 0) {
        return to_string(hours) + "h " + to_string(minutes) + "m";
    }

    return to_string(minutes) + "m";
}

// -------------------- File Handling --------------------

bool saveTasks(const vector<Task>& tasks) {
    ofstream file("tasks.txt");

    if (!file) return false;

    for (const Task& task : tasks) {
        file << task.subject << "|"
             << task.difficulty << "|"
             << task.daysLeft << "|"
             << task.completed << "\n";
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
        char firstSeparator, secondSeparator;

        if (getline(row, task.subject, '|') &&
            row >> task.difficulty >> firstSeparator
                >> task.daysLeft >> secondSeparator >> completed) {

            row >> ws;

            if (row.eof() &&
                firstSeparator == '|' &&
                secondSeparator == '|' &&
                !task.subject.empty() &&
                task.difficulty >= 1 && task.difficulty <= 5 &&
                task.daysLeft >= 0 && task.daysLeft <= 3650 &&
                (completed == 0 || completed == 1)) {

                task.completed = (completed == 1);
                tasks.push_back(task);
            }
        }
    }

    return tasks;
}

bool saveSession(int minutes, string subject) {
    ofstream file("progress.txt", ios::app);

    if (!file) return false;

    file << minutes << "|" << subject << "\n";
    return file.good();
}

vector<SessionLog> loadSessions() {
    vector<SessionLog> sessions;
    ifstream file("progress.txt");
    string line;

    while (getline(file, line)) {
        size_t separator = line.find('|');
        string minutesText;
        string subject;

        if (separator == string::npos) {
            minutesText = line;
            subject = "General Study";
        } else {
            minutesText = line.substr(0, separator);
            subject = line.substr(separator + 1);
        }

        stringstream input(minutesText);
        SessionLog session;

        if (input >> session.minutes) {
            input >> ws;

            if (input.eof() && session.minutes > 0) {
                session.subject = subject.empty() ? "General Study" : subject;
                sessions.push_back(session);
            }
        }
    }

    return sessions;
}

// -------------------- Task Priority --------------------

int getPriority(const Task& task) {
    int urgency;

    if (task.daysLeft <= 1) urgency = 5;
    else if (task.daysLeft <= 3) urgency = 4;
    else if (task.daysLeft <= 7) urgency = 3;
    else if (task.daysLeft <= 14) urgency = 2;
    else urgency = 1;

    return task.difficulty + urgency;
}

string getPriorityLabel(const Task& task) {
    if (task.completed) return "DONE";

    int score = getPriority(task);

    if (task.daysLeft <= 1 || score >= 9) return "URGENT";
    if (task.daysLeft <= 3 || score >= 7) return "HIGH";
    if (score >= 5) return "MEDIUM";

    return "LOW";
}

// -------------------- Task Management --------------------

void viewTasks(const vector<Task>& tasks) {
    if (tasks.empty()) {
        cout << "\nNo tasks found. Add a task first.\n";
        return;
    }

    cout << "\n--- YOUR TASKS ---\n";

    for (size_t i = 0; i < tasks.size(); i++) {
        cout << "\n" << i + 1 << ". " << tasks[i].subject << "\n";
        cout << "   Difficulty: " << tasks[i].difficulty << "/5\n";
        cout << "   Days left: " << tasks[i].daysLeft << "\n";
        cout << "   Priority: " << getPriority(tasks[i])
             << "/10 (" << getPriorityLabel(tasks[i]) << ")\n";
        cout << "   Status: " << (tasks[i].completed ? "Completed" : "Pending") << "\n";
    }
}

void addTask(vector<Task>& tasks) {
    Task task;

    cout << "\nEnter subject or task name: ";
    getline(cin, task.subject);

    if (task.subject.empty() || task.subject.find('|') != string::npos) {
        cout << "Task name cannot be empty or contain the | symbol.\n";
        return;
    }

    task.difficulty = readInt("Difficulty (1-5): ", 1, 5);
    task.daysLeft = readInt("Days until deadline (0 if due today): ", 0, 3650);
    task.completed = false;

    tasks.push_back(task);

    if (saveTasks(tasks)) cout << "Task added successfully.\n";
    else cout << "Task added, but it could not be saved.\n";
}

void editTask(vector<Task>& tasks) {
    viewTasks(tasks);
    if (tasks.empty()) return;

    int number = readInt("\nEnter task number to edit: ", 1, static_cast<int>(tasks.size()));
    Task& task = tasks[number - 1];

    cout << "Enter new task name: ";
    string newSubject;
    getline(cin, newSubject);

    if (newSubject.empty() || newSubject.find('|') != string::npos) {
        cout << "Invalid task name. Task was not changed.\n";
        return;
    }

    task.subject = newSubject;
    task.difficulty = readInt("New difficulty (1-5): ", 1, 5);
    task.daysLeft = readInt("New days until deadline: ", 0, 3650);

    if (saveTasks(tasks)) cout << "Task updated successfully.\n";
    else cout << "Task updated, but it could not be saved.\n";
}

void toggleTaskComplete(vector<Task>& tasks) {
    viewTasks(tasks);
    if (tasks.empty()) return;

    int number = readInt("\nEnter task number: ", 1, static_cast<int>(tasks.size()));
    tasks[number - 1].completed = !tasks[number - 1].completed;

    if (saveTasks(tasks)) {
        cout << "Task status changed.\n";
    } else {
        cout << "Status changed, but it could not be saved.\n";
    }
}

void deleteTask(vector<Task>& tasks) {
    viewTasks(tasks);
    if (tasks.empty()) return;

    cout << "\n1. Delete one task\n";
    cout << "2. Delete all completed tasks\n";
    cout << "0. Cancel\n";

    int option = readInt("Choose an option: ", 0, 2);

    if (option == 1) {
        int number = readInt("Enter task number to delete: ", 1, static_cast<int>(tasks.size()));
        tasks.erase(tasks.begin() + number - 1);
    } else if (option == 2) {
        vector<Task> remaining;

        for (const Task& task : tasks) {
            if (!task.completed) {
                remaining.push_back(task);
            }
        }

        tasks = remaining;
    } else {
        return;
    }

    if (saveTasks(tasks)) cout << "Task list updated.\n";
    else cout << "Task list changed, but it could not be saved.\n";
}

// -------------------- Focus Timer --------------------

void startFocusTimer(vector<Task>& tasks, int selectedIndex = -1, int defaultMinutes = 25) {
    string subject = "General Study";

    if (selectedIndex >= 0 && selectedIndex < static_cast<int>(tasks.size())) {
        subject = tasks[selectedIndex].subject;
    } else {
        vector<int> pendingTasks;

        for (size_t i = 0; i < tasks.size(); i++) {
            if (!tasks[i].completed) {
                pendingTasks.push_back(static_cast<int>(i));
            }
        }

        if (!pendingTasks.empty()) {
            cout << "\nSelect a task:\n";
            cout << "0. General Study\n";

            for (size_t i = 0; i < pendingTasks.size(); i++) {
                int index = pendingTasks[i];
                cout << i + 1 << ". " << tasks[index].subject << "\n";
            }

            int choice = readInt("Choose a task: ", 0, static_cast<int>(pendingTasks.size()));

            if (choice > 0) {
                selectedIndex = pendingTasks[choice - 1];
                subject = tasks[selectedIndex].subject;
            }
        }
    }

    int minutes = readIntWithDefault(
        "Focus time in minutes (1-180) [Enter for " + to_string(defaultMinutes) + "]: ",
        1, 180, defaultMinutes
    );
    if (!cin) return;

    int totalSeconds = minutes * 60;

    cout << "\nFocus session started for " << subject << ".\n";
    cout << "Keep this window open until the timer finishes.\n";

    for (int remaining = totalSeconds; remaining > 0; remaining--) {
        cout << "\rTime left: " << remaining / 60 << ":"
             << (remaining % 60 < 10 ? "0" : "")
             << remaining % 60 << "   " << flush;

        this_thread::sleep_for(chrono::seconds(1));
    }

    cout << "\rTime left: 0:00\n";
    cout << "Focus session completed.\n";

    if (saveSession(minutes, subject)) {
        cout << "Study session saved.\n";
    } else {
        cout << "Could not save the study session.\n";
    }

    if (selectedIndex >= 0 && selectedIndex < static_cast<int>(tasks.size())) {
        int done = readInt("Mark this task as completed? (1 = Yes, 0 = No): ", 0, 1);

        if (done == 1) {
            tasks[selectedIndex].completed = true;

            if (saveTasks(tasks)) cout << "Task marked as completed.\n";
        }
    }
}

// -------------------- Study Plan --------------------

void generateStudyPlan(vector<Task>& tasks) {
    vector<int> order;
    int totalPriority = 0;

    for (size_t i = 0; i < tasks.size(); i++) {
        if (!tasks[i].completed) {
            order.push_back(static_cast<int>(i));
            totalPriority += getPriority(tasks[i]);
        }
    }

    if (order.empty()) {
        cout << "\nThere are no pending tasks.\n";
        return;
    }

    // Put the highest-priority task first.
    for (size_t i = 0; i < order.size(); i++) {
        size_t best = i;

        for (size_t j = i + 1; j < order.size(); j++) {
            int currentPriority = getPriority(tasks[order[j]]);
            int bestPriority = getPriority(tasks[order[best]]);

            if (currentPriority > bestPriority ||
                (currentPriority == bestPriority &&
                 tasks[order[j]].daysLeft < tasks[order[best]].daysLeft)) {
                best = j;
            }
        }

        int temp = order[i];
        order[i] = order[best];
        order[best] = temp;
    }

    double hours = readDouble("Available study hours (0.25-24): ", 0.25, 24.0);
    int availableMinutes = static_cast<int>(hours * 60 + 0.5);
    int allocatedMinutes = 0;
    vector<int> timeSlots;

    for (int index : order) {
        int minutes = availableMinutes * getPriority(tasks[index]) / totalPriority;
        timeSlots.push_back(minutes);
        allocatedMinutes += minutes;
    }

    // Add the remaining minutes to the first task.
    timeSlots[0] += availableMinutes - allocatedMinutes;

    cout << "\n--- YOUR STUDY PLAN ---\n";
    cout << "Total study time: " << formatTime(availableMinutes) << "\n";

    for (size_t i = 0; i < order.size(); i++) {
        int index = order[i];

        cout << "\n" << i + 1 << ". " << tasks[index].subject << "\n";
        cout << "   Priority: " << getPriority(tasks[index]) << "/10\n";
        cout << "   Recommended time: " << formatTime(timeSlots[i]) << "\n";
    }

    if (timeSlots[0] > 0) {
        int timerMinutes = timeSlots[0];

        if (timerMinutes > 180) timerMinutes = 180;

        cout << "\nStart with: " << tasks[order[0]].subject << "\n";
        int startNow = readInt("Start its focus timer? (1 = Yes, 0 = No): ", 0, 1);

        if (startNow == 1) {
            startFocusTimer(tasks, order[0], timerMinutes);
        }
    } else {
        cout << "\nNo time was allocated to the highest-priority task.\n";
    }
}

// -------------------- Study Progress --------------------

void showProgress() {
    vector<SessionLog> sessions = loadSessions();

    if (sessions.empty()) {
        cout << "\nNo study sessions recorded yet.\n";
        return;
    }

    int totalMinutes = 0;
    vector<SubjectSummary> subjects;

    for (const SessionLog& session : sessions) {
        totalMinutes += session.minutes;
        bool found = false;

        for (SubjectSummary& item : subjects) {
            if (item.subject == session.subject) {
                item.totalMinutes += session.minutes;
                found = true;
                break;
            }
        }

        if (!found) {
            SubjectSummary item;
            item.subject = session.subject;
            item.totalMinutes = session.minutes;
            subjects.push_back(item);
        }
    }

    int topIndex = 0;

    for (size_t i = 1; i < subjects.size(); i++) {
        if (subjects[i].totalMinutes > subjects[topIndex].totalMinutes) {
            topIndex = static_cast<int>(i);
        }
    }

    int average = totalMinutes / static_cast<int>(sessions.size());

    cout << "\n--- YOUR STUDY PROGRESS ---\n";
    cout << "Completed sessions: " << sessions.size() << "\n";
    cout << "Total study time: " << formatTime(totalMinutes) << "\n";
    cout << "Average session: " << formatTime(average) << "\n";
    cout << "Most studied subject: " << subjects[topIndex].subject << "\n";

    cout << "\nTime by subject:\n";

    for (const SubjectSummary& item : subjects) {
        cout << item.subject << ": " << formatTime(item.totalMinutes) << "\n";
    }
}

// -------------------- Main Menu --------------------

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
        cout << "5. Toggle task complete / pending\n";
        cout << "6. Delete task(s)\n";
        cout << "7. Start focus timer\n";
        cout << "8. View study progress\n";
        cout << "0. Exit\n";

        choice = readInt("Choose an option: ", 0, 8);

        if (!cin) {
            cout << "\nInput closed. Exiting...\n";
            break;
        }

        switch (choice) {
            case 1: addTask(tasks); break;
            case 2: viewTasks(tasks); break;
            case 3: editTask(tasks); break;
            case 4: generateStudyPlan(tasks); break;
            case 5: toggleTaskComplete(tasks); break;
            case 6: deleteTask(tasks); break;
            case 7: startFocusTimer(tasks); break;
            case 8: showProgress(); break;
            case 0: cout << "Goodbye!\n"; break;
        }
    } while (choice != 0 && cin);

    return 0;
}