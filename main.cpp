#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <cstdio>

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

// -------------------- Input & Formatting Helpers --------------------

string trim(const string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

bool parseStrictInt(const string& text, int& outValue) {
    string cleaned = trim(text);
    if (cleaned.empty() || cleaned.size() > 9) return false;

    for (size_t i = 0; i < cleaned.size(); i++) {
        if (cleaned[i] < '0' || cleaned[i] > '9') return false;
    }

    outValue = stoi(cleaned);
    return true;
}

bool parseStrictDouble(const string& text, double& outValue) {
    string cleaned = trim(text);
    if (cleaned.empty() || cleaned.size() > 10) return false;

    int dotCount = 0;
    int digitCount = 0;

    for (size_t i = 0; i < cleaned.size(); i++) {
        if (cleaned[i] == '.') {
            dotCount++;
        } else if (cleaned[i] >= '0' && cleaned[i] <= '9') {
            digitCount++;
        } else {
            return false;
        }
    }

    if (dotCount > 1 || digitCount == 0) return false;

    outValue = stod(cleaned);
    return true;
}

int readInt(const string& prompt, int minimum, int maximum) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) return minimum;

        int value;
        if (parseStrictInt(line, value) && value >= minimum && value <= maximum) {
            return value;
        }
        cout << "Invalid input. Enter a whole number (" << minimum << "-" << maximum << ").\n";
    }
}

int readIntWithDefault(const string& prompt, int minimum, int maximum, int defaultValue) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) return defaultValue;

        string cleaned = trim(line);
        if (cleaned.empty()) return defaultValue;

        int value;
        if (parseStrictInt(cleaned, value) && value >= minimum && value <= maximum) {
            return value;
        }
        cout << "Invalid input. Press Enter for " << defaultValue
             << " or enter a number (" << minimum << "-" << maximum << ").\n";
    }
}

double readDouble(const string& prompt, double minimum, double maximum) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) return minimum;

        double value;
        if (parseStrictDouble(line, value) && value >= minimum && value <= maximum) {
            return value;
        }
        cout << "Invalid input. Enter a number (" << minimum << "-" << maximum << ").\n";
    }
}

string padRight(string text, size_t width) {
    while (text.size() < width) {
        text += " ";
    }
    return text;
}

string formatTime(int totalMinutes) {
    int hours = totalMinutes / 60;
    int minutes = totalMinutes % 60;
    string result = "";

    if (hours > 0) result += to_string(hours) + "h ";
    result += to_string(minutes) + "m";
    return result;
}

// -------------------- File Handling (Safe Backup & Restore) --------------------

bool saveTasks(const vector<Task>& tasks) {
    ofstream file("tasks.tmp");
    if (!file) return false;

    for (size_t i = 0; i < tasks.size(); i++) {
        file << tasks[i].subject << "|"
             << tasks[i].difficulty << "|"
             << tasks[i].daysLeft << "|"
             << (tasks[i].completed ? 1 : 0) << "\n";
    }

    file.flush();
    bool writeOk = file.good();
    file.close();

    if (!writeOk) {
        remove("tasks.tmp");
        return false;
    }

    ifstream existing("tasks.txt");
    bool hasOriginal = existing.good();
    existing.close();

    if (hasOriginal) {
        remove("tasks.bak");
        if (rename("tasks.txt", "tasks.bak") != 0) {
            remove("tasks.tmp");
            return false;
        }
    }

    if (rename("tasks.tmp", "tasks.txt") != 0) {
        if (hasOriginal) {
            rename("tasks.bak", "tasks.txt");
        }
        remove("tasks.tmp");
        return false;
    }

    if (hasOriginal) {
        remove("tasks.bak");
    }
    return true;
}

vector<Task> loadTasks() {
    vector<Task> tasks;
    ifstream file("tasks.txt");
    string line;

    while (getline(file, line)) {
        size_t p1 = line.find('|');
        if (p1 == string::npos) continue;

        size_t p2 = line.find('|', p1 + 1);
        if (p2 == string::npos) continue;

        size_t p3 = line.find('|', p2 + 1);
        if (p3 == string::npos) continue;

        if (line.find('|', p3 + 1) != string::npos) continue;

        string subject = trim(line.substr(0, p1));
        string diffPart = line.substr(p1 + 1, p2 - p1 - 1);
        string daysPart = line.substr(p2 + 1, p3 - p2 - 1);
        string compPart = line.substr(p3 + 1);

        Task task;
        int completedFlag = 0;
        task.subject = subject;

        if (!task.subject.empty() &&
            parseStrictInt(diffPart, task.difficulty) &&
            parseStrictInt(daysPart, task.daysLeft) &&
            parseStrictInt(compPart, completedFlag) &&
            task.difficulty >= 1 && task.difficulty <= 5 &&
            task.daysLeft >= 0 && task.daysLeft <= 3650 &&
            (completedFlag == 0 || completedFlag == 1)) {
            task.completed = (completedFlag == 1);
            tasks.push_back(task);
        }
    }
    return tasks;
}

bool saveSession(int minutes, const string& subject) {
    ofstream file("progress.txt", ios::app);
    if (!file) return false;

    string cleanSubject = trim(subject);
    if (cleanSubject.empty()) cleanSubject = "General Study";

    file << minutes << "|" << cleanSubject << "\n";
    file.flush();
    bool writeOk = file.good();
    file.close();
    return writeOk;
}

vector<SessionLog> loadSessions() {
    vector<SessionLog> sessions;
    ifstream file("progress.txt");
    string line;

    while (getline(file, line)) {
        size_t barPos = line.find('|');
        if (barPos == string::npos) continue;
        if (line.find('|', barPos + 1) != string::npos) continue;

        string minPart = line.substr(0, barPos);
        string subject = trim(line.substr(barPos + 1));

        SessionLog entry;
        if (parseStrictInt(minPart, entry.minutes) && entry.minutes > 0) {
            entry.subject = subject.empty() ? "General Study" : subject;
            sessions.push_back(entry);
        }
    }
    return sessions;
}

// -------------------- Priority & Task Management --------------------

int getPriority(const Task& task) {
    int urgency = 1;
    if (task.daysLeft <= 1) urgency = 5;
    else if (task.daysLeft <= 3) urgency = 4;
    else if (task.daysLeft <= 7) urgency = 3;
    else if (task.daysLeft <= 14) urgency = 2;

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

void viewTasks(const vector<Task>& tasks) {
    if (tasks.empty()) {
        cout << "\nNo tasks found. Add a task first.\n";
        return;
    }

    int pending = 0;
    int completed = 0;
    for (size_t i = 0; i < tasks.size(); i++) {
        if (tasks[i].completed) completed++;
        else pending++;
    }

    cout << "\n--- YOUR TASKS (" << pending << " Pending, " << completed << " Completed) ---\n";
    cout << padRight("#", 4)
         << padRight("Subject / Task", 26)
         << padRight("Diff", 8)
         << padRight("Due", 9)
         << padRight("Priority", 10)
         << padRight("Level", 9)
         << "Status\n";
    cout << "---------------------------------------------------------------------------\n";

    for (size_t i = 0; i < tasks.size(); i++) {
        string title = tasks[i].subject;
        if (title.size() > 24) title = title.substr(0, 21) + "...";

        string dueText = (tasks[i].daysLeft == 0) ? "Today" : to_string(tasks[i].daysLeft) + "d";

        cout << padRight(to_string(i + 1), 4)
             << padRight(title, 26)
             << padRight(to_string(tasks[i].difficulty) + "/5", 8)
             << padRight(dueText, 9)
             << padRight(to_string(getPriority(tasks[i])) + "/10", 10)
             << padRight(getPriorityLabel(tasks[i]), 9)
             << (tasks[i].completed ? "Completed" : "Pending") << "\n";
    }
}

void addTask(vector<Task>& tasks) {
    Task task;
    cout << "\nEnter subject or task name: ";
    if (!getline(cin, task.subject)) return;
    task.subject = trim(task.subject);

    if (task.subject.empty() || task.subject.find('|') != string::npos) {
        cout << "Task name cannot be empty or contain the '|' symbol.\n";
        return;
    }

    task.difficulty = readInt("Difficulty (1-5): ", 1, 5);
    if (!cin) return;

    task.daysLeft = readInt("Days until deadline (0 if due today): ", 0, 3650);
    if (!cin) return;

    task.completed = false;
    tasks.push_back(task);

    if (saveTasks(tasks)) {
        cout << "Task added (Priority: " << getPriority(task) << "/10) and saved.\n";
    } else {
        cout << "Task added, but tasks.txt could not be saved.\n";
    }
}

void editTask(vector<Task>& tasks) {
    viewTasks(tasks);
    if (tasks.empty()) return;

    int number = readInt("\nEnter task # to edit (0 to cancel): ", 0, static_cast<int>(tasks.size()));
    if (!cin || number == 0) return;

    Task& task = tasks[number - 1];
    cout << "Press Enter to keep current name [" << task.subject << "]: ";
    string newSubject;
    if (!getline(cin, newSubject)) return;
    newSubject = trim(newSubject);

    if (!newSubject.empty()) {
        if (newSubject.find('|') != string::npos) {
            cout << "Invalid task name. Edit cancelled.\n";
            return;
        }
        task.subject = newSubject;
    }

    int newDiff = readIntWithDefault(
        "New difficulty (1-5) [Enter for " + to_string(task.difficulty) + "]: ",
        1, 5, task.difficulty);
    if (!cin) return;

    int newDays = readIntWithDefault(
        "New days left (0-3650) [Enter for " + to_string(task.daysLeft) + "]: ",
        0, 3650, task.daysLeft);
    if (!cin) return;

    task.difficulty = newDiff;
    task.daysLeft = newDays;

    if (saveTasks(tasks)) cout << "Task updated successfully.\n";
    else cout << "Task updated, but tasks.txt could not be saved.\n";
}

void toggleTaskComplete(vector<Task>& tasks) {
    viewTasks(tasks);
    if (tasks.empty()) return;

    int number = readInt("\nEnter task # to toggle Complete/Pending (0 to cancel): ",
                         0, static_cast<int>(tasks.size()));
    if (!cin || number == 0) return;

    tasks[number - 1].completed = !tasks[number - 1].completed;

    if (saveTasks(tasks)) {
        cout << "Marked '" << tasks[number - 1].subject << "' as "
             << (tasks[number - 1].completed ? "Completed.\n" : "Pending.\n");
    } else {
        cout << "Status changed, but tasks.txt could not be saved.\n";
    }
}

void deleteTask(vector<Task>& tasks) {
    viewTasks(tasks);
    if (tasks.empty()) return;

    cout << "\n1. Delete one task\n";
    cout << "2. Delete all completed tasks\n";
    cout << "0. Cancel\n";
    int option = readInt("Choose option: ", 0, 2);
    if (!cin || option == 0) return;

    if (option == 1) {
        int number = readInt("Enter task # to delete: ", 1, static_cast<int>(tasks.size()));
        if (!cin) return;

        tasks.erase(tasks.begin() + number - 1);
        if (saveTasks(tasks)) cout << "Task deleted successfully.\n";
        else cout << "Task deleted, but tasks.txt could not be saved.\n";
    } else {
        vector<Task> remaining;
        int removedCount = 0;

        for (size_t i = 0; i < tasks.size(); i++) {
            if (tasks[i].completed) removedCount++;
            else remaining.push_back(tasks[i]);
        }

        if (removedCount == 0) {
            cout << "No completed tasks to remove.\n";
            return;
        }

        tasks = remaining;
        if (saveTasks(tasks)) cout << "Removed " << removedCount << " completed task(s).\n";
        else cout << "Removed tasks, but tasks.txt could not be saved.\n";
    }
}

// -------------------- Focus Timer (Steady Clock + Low CPU Sleep) --------------------

void startFocusTimer(vector<Task>& tasks, int preselectedIndex = -1, int defaultMinutes = 25) {
    int selectedIndex = preselectedIndex;
    string subjectName = "General Study";

    if (selectedIndex >= 0 && selectedIndex < static_cast<int>(tasks.size())) {
        subjectName = tasks[selectedIndex].subject;
    } else {
        vector<int> pendingIndices;
        for (size_t i = 0; i < tasks.size(); i++) {
            if (!tasks[i].completed) pendingIndices.push_back(static_cast<int>(i));
        }

        if (!pendingIndices.empty()) {
            cout << "\nSelect a task for this focus session:\n";
            cout << "0. General Study (not linked to a task)\n";
            for (size_t i = 0; i < pendingIndices.size(); i++) {
                int idx = pendingIndices[i];
                cout << (i + 1) << ". " << tasks[idx].subject
                     << " (Priority " << getPriority(tasks[idx]) << "/10)\n";
            }

            int pick = readInt("Choose task: ", 0, static_cast<int>(pendingIndices.size()));
            if (!cin) return;

            if (pick > 0) {
                selectedIndex = pendingIndices[pick - 1];
                subjectName = tasks[selectedIndex].subject;
            }
        }
    }

    int minutes = readIntWithDefault(
        "Focus duration in minutes (1-180) [Press Enter for " + to_string(defaultMinutes) + "]: ",
        1, 180, defaultMinutes);
    if (!cin) return;

    int totalSeconds = minutes * 60;
    auto startTime = chrono::steady_clock::now();
    int lastElapsed = -1;

    cout << "\nFocus session started for '" << subjectName << "' (" << minutes << " min).\n";
    cout << "Keep this console window open until the countdown finishes.\n\n";

    while (true) {
        auto now = chrono::steady_clock::now();
        int elapsed = static_cast<int>(chrono::duration_cast<chrono::seconds>(now - startTime).count());
        if (elapsed >= totalSeconds) break;

        if (elapsed != lastElapsed) {
            lastElapsed = elapsed;
            int remaining = totalSeconds - elapsed;
            int percent = (elapsed * 100) / totalSeconds;
            int filled = (elapsed * 20) / totalSeconds;
            int minsLeft = remaining / 60;
            int secsLeft = remaining % 60;

            cout << "\r[" << string(filled, '#') << string(20 - filled, '-') << "] "
                 << percent << "% | Time left: "
                 << minsLeft << ":" << (secsLeft < 10 ? "0" : "") << secsLeft
                 << "   " << flush;
        }

        this_thread::sleep_for(chrono::milliseconds(200));
    }

    cout << "\r[####################] 100% | Time left: 0:00   \n";
    cout << "\nFocus session completed!\n";

    if (saveSession(minutes, subjectName)) {
        cout << "Saved " << minutes << " minute(s) under '" << subjectName << "'.\n";
    } else {
        cout << "Could not save this session to progress.txt.\n";
    }

    if (selectedIndex >= 0 && selectedIndex < static_cast<int>(tasks.size())) {
        int markDone = readInt("Mark '" + tasks[selectedIndex].subject + "' as completed? (1 = Yes, 0 = No): ", 0, 1);
        if (!cin) return;

        if (markDone == 1) {
            tasks[selectedIndex].completed = true;
            if (saveTasks(tasks)) cout << "Task marked as completed.\n";
        }
    }
}

// -------------------- Study Plan & Progress Analytics --------------------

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
        cout << "\nThere are no pending tasks. Add a task first.\n";
        return;
    }

    // Selection sort: highest priority first; ties broken by earliest deadline
    for (size_t i = 0; i < order.size(); i++) {
        size_t best = i;
        for (size_t j = i + 1; j < order.size(); j++) {
            int pBest = getPriority(tasks[order[best]]);
            int pCurr = getPriority(tasks[order[j]]);

            if (pCurr > pBest ||
                (pCurr == pBest && tasks[order[j]].daysLeft < tasks[order[best]].daysLeft)) {
                best = j;
            }
        }
        int temp = order[i];
        order[i] = order[best];
        order[best] = temp;
    }

    double hours = readDouble("\nAvailable study hours today (0.25 - 24): ", 0.25, 24.0);
    if (!cin) return;

    int availableMinutes = static_cast<int>(hours * 60.0 + 0.5);
    int allocatedMinutes = 0;
    vector<int> timeSlots;

    for (size_t i = 0; i < order.size(); i++) {
        int minutes = (availableMinutes * getPriority(tasks[order[i]])) / totalPriority;
        timeSlots.push_back(minutes);
        allocatedMinutes += minutes;
    }
    timeSlots[0] += (availableMinutes - allocatedMinutes);

    cout << "\n--- YOUR RECOMMENDED STUDY PLAN ---\n";
    cout << "Total study time: " << formatTime(availableMinutes) << "\n";

    for (size_t i = 0; i < order.size(); i++) {
        int idx = order[i];
        int mins = timeSlots[i];

        cout << "\n" << (i + 1) << ". " << tasks[idx].subject
             << " [" << getPriorityLabel(tasks[idx]) << "]\n";
        cout << "   Priority: " << getPriority(tasks[idx])
             << "/10 | Difficulty: " << tasks[idx].difficulty
             << "/5 | Days left: " << tasks[idx].daysLeft << "\n";

        if (mins == 0) {
            cout << "   Recommended time: 0m (Defer to next session)\n";
        } else {
            cout << "   Recommended time: " << formatTime(mins);
            if (mins >= 50) {
                cout << " (Include a 5-minute break every 45 minutes)";
            }
            cout << "\n";
        }
    }

    int topTaskIdx = order[0];
    int recommendedBlock = timeSlots[0];

    if (recommendedBlock > 0) {
        if (recommendedBlock > 180) recommendedBlock = 180;

        cout << "\nStart with: " << tasks[topTaskIdx].subject
             << " (" << formatTime(timeSlots[0]) << ")\n";

        int startNow = readInt("Start focus timer for this task now? (1 = Yes, 0 = No): ", 0, 1);
        if (!cin) return;

        if (startNow == 1) {
            startFocusTimer(tasks, topTaskIdx, recommendedBlock);
        }
    } else {
        cout << "\nNo study time was allocated to the highest-priority task.\n";
    }
}

void showProgress() {
    vector<SessionLog> sessions = loadSessions();
    if (sessions.empty()) {
        cout << "\nNo study sessions recorded yet. Run the Focus Timer first.\n";
        return;
    }

    int totalMinutes = 0;
    vector<SubjectSummary> breakdown;

    for (size_t i = 0; i < sessions.size(); i++) {
        totalMinutes += sessions[i].minutes;

        bool found = false;
        for (size_t j = 0; j < breakdown.size(); j++) {
            if (breakdown[j].subject == sessions[i].subject) {
                breakdown[j].totalMinutes += sessions[i].minutes;
                found = true;
                break;
            }
        }
        if (!found) {
            SubjectSummary item;
            item.subject = sessions[i].subject;
            item.totalMinutes = sessions[i].minutes;
            breakdown.push_back(item);
        }
    }

    string topSubject = breakdown[0].subject;
    int topMinutes = breakdown[0].totalMinutes;
    for (size_t i = 1; i < breakdown.size(); i++) {
        if (breakdown[i].totalMinutes > topMinutes) {
            topMinutes = breakdown[i].totalMinutes;
            topSubject = breakdown[i].subject;
        }
    }

    int avgMinutes = totalMinutes / static_cast<int>(sessions.size());

    cout << "\n--- YOUR STUDY PROGRESS ---\n";
    cout << "Completed focus sessions : " << sessions.size() << "\n";
    cout << "Total focused study time : " << formatTime(totalMinutes) << "\n";
    cout << "Average session length   : " << formatTime(avgMinutes) << "\n";
    cout << "Most studied subject     : " << topSubject << " (" << formatTime(topMinutes) << ")\n";

    cout << "\nTime by Subject:\n";
    for (size_t i = 0; i < breakdown.size(); i++) {
        cout << "  - " << breakdown[i].subject << ": " << formatTime(breakdown[i].totalMinutes) << "\n";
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
            cout << "\nInput stream closed. Exiting...\n";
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
            case 0: cout << "Your data is saved. Goodbye!\n"; break;
        }
    } while (choice != 0 && cin);

    return 0;
}