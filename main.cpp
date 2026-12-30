#include <iostream>
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <ctime>
#ifdef _WIN32
#include <windows.h>
#include <cstdio>

volatile LONG timerActive = 0;
volatile LONG timerCancelled = 0;

BOOL WINAPI handleConsoleControl(DWORD controlType) {
    if (controlType == CTRL_C_EVENT || controlType == CTRL_BREAK_EVENT) {
        if (InterlockedCompareExchange(&timerActive, 0, 0) == 1) {
            InterlockedExchange(&timerCancelled, 1);
            return TRUE;
        }
    }
    return FALSE;
}
#endif

using namespace std;

struct Task {
    string name;
    string subject;
    int difficulty;
    bool hasDeadline;
    int daysLeft;
    bool completed;
};

struct SessionLog {
    string date;
    int minutes;
    string subject;
};

struct SubjectSummary {
    string subject;
    int totalMinutes;
};

string trim(const string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

bool parseInt(const string& text, int& value) {
    string cleaned = trim(text);
    if (cleaned.empty()) return false;

    try {
        size_t position = 0;
        int parsed = stoi(cleaned, &position);
        if (position != cleaned.size()) return false;
        value = parsed;
        return true;
    } catch (...) {
        return false;
    }
}

int readInt(const string& prompt, int minimum, int maximum) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) return minimum;

        line = trim(line);
        try {
            size_t position = 0;
            int value = stoi(line, &position);
            if (!line.empty() && position == line.size() &&
                value >= minimum && value <= maximum) {
                return value;
            }
        } catch (...) {
        }

        cout << "Invalid input. Enter a number from "
             << minimum << " to " << maximum << ".\n";
    }
}

int readIntWithDefault(const string& prompt, int minimum, int maximum, int defaultValue) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) return defaultValue;
        line = trim(line);
        if (line.empty()) return defaultValue;

        try {
            size_t position = 0;
            int value = stoi(line, &position);
            if (position == line.size() && value >= minimum && value <= maximum) {
                return value;
            }
        } catch (...) {
        }

        cout << "Enter a number from " << minimum << " to " << maximum
             << ", or press Enter for " << defaultValue << ".\n";
    }
}

bool readYesNo(const string& prompt) {
    string answer;
    while (true) {
        cout << prompt;
        if (!getline(cin, answer)) return false;
        answer = trim(answer);

        if (answer == "y" || answer == "Y" || answer == "yes" || answer == "Yes" || answer == "YES") {
            return true;
        }
        if (answer == "n" || answer == "N" || answer == "no" || answer == "No" || answer == "NO") {
            return false;
        }
        cout << "Please enter yes or no.\n";
    }
}

double readHours(const string& prompt, double minimum, double maximum) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) return minimum;
        line = trim(line);

        try {
            size_t position = 0;
            double value = stod(line, &position);
            if (!line.empty() && position == line.size() &&
                value >= minimum && value <= maximum) {
                return value;
            }
        } catch (...) {
        }

        cout << "Invalid input. Enter hours from " << minimum
             << " to " << maximum << ".\n";
    }
}

string readText(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        if (!getline(cin, value)) return "";
        value = trim(value);

        if (!value.empty() && value.find('|') == string::npos) {
            return value;
        }
        cout << "This field cannot be empty or contain the | symbol.\n";
    }
}

string padRight(string text, size_t width) {
    if (text.size() > width) text = text.substr(0, width - 3) + "...";
    while (text.size() < width) text += " ";
    return text;
}

string formatTime(int totalMinutes) {
    int hours = totalMinutes / 60;
    int minutes = totalMinutes % 60;
    string result;

    if (hours > 0) result += to_string(hours) + "h ";
    result += to_string(minutes) + "m";
    return result;
}

int getPriority(const Task& task) {
    int urgency = 1;

    if (task.hasDeadline) {
        if (task.daysLeft <= 1) urgency = 5;
        else if (task.daysLeft <= 3) urgency = 4;
        else if (task.daysLeft <= 7) urgency = 3;
        else if (task.daysLeft <= 14) urgency = 2;
    }

    return task.difficulty + urgency;
}

string getPriorityLabel(const Task& task) {
    if (task.completed) return "DONE";

    int priority = getPriority(task);
    if (task.hasDeadline && task.daysLeft <= 1) return "URGENT";
    if (priority >= 9) return "URGENT";
    if (priority >= 7) return "HIGH";
    if (priority >= 5) return "MEDIUM";
    return "LOW";
}

bool saveTasks(const vector<Task>& tasks) {
    ofstream file("tasks.txt");
    if (!file) return false;

    for (size_t i = 0; i < tasks.size(); i++) {
        file << tasks[i].name << "|"
             << tasks[i].subject << "|"
             << tasks[i].difficulty << "|"
             << (tasks[i].hasDeadline ? 1 : 0) << "|"
             << tasks[i].daysLeft << "|"
             << (tasks[i].completed ? 1 : 0) << "\n";
    }

    return file.good();
}

vector<Task> loadTasks() {
    vector<Task> tasks;
    ifstream file("tasks.txt");
    string line;

    while (getline(file, line)) {
        vector<string> fields;
        size_t start = 0;
        size_t bar = line.find('|');

        while (bar != string::npos) {
            fields.push_back(line.substr(start, bar - start));
            start = bar + 1;
            bar = line.find('|', start);
        }
        fields.push_back(line.substr(start));

        Task task;
        int difficulty, deadlineFlag, daysLeft, completedFlag;

        // Read the previous four-field format as well.
        if (fields.size() == 4) {
            task.name = trim(fields[0]);
            task.subject = task.name;

            if (!parseInt(fields[1], difficulty) ||
                !parseInt(fields[2], daysLeft) ||
                !parseInt(fields[3], completedFlag)) {
                continue;
            }

            deadlineFlag = 1;
        } else if (fields.size() == 6) {
            task.name = trim(fields[0]);
            task.subject = trim(fields[1]);

            if (!parseInt(fields[2], difficulty) ||
                !parseInt(fields[3], deadlineFlag) ||
                !parseInt(fields[4], daysLeft) ||
                !parseInt(fields[5], completedFlag)) {
                continue;
            }
        } else {
            continue;
        }

        if (task.name.empty() || task.subject.empty() ||
            difficulty < 1 || difficulty > 5 ||
            (deadlineFlag != 0 && deadlineFlag != 1) ||
            daysLeft < 0 || daysLeft > 3650 ||
            (completedFlag != 0 && completedFlag != 1)) {
            continue;
        }

        task.difficulty = difficulty;
        task.hasDeadline = (deadlineFlag == 1);
        task.daysLeft = daysLeft;
        task.completed = (completedFlag == 1);
        tasks.push_back(task);
    }

    return tasks;
}

string getTodayDate() {
    time_t now = time(nullptr);
    tm* local = localtime(&now);
    if (local == nullptr) return "Unknown";

    char date[11];
    strftime(date, sizeof(date), "%Y-%m-%d", local);
    return date;
}

bool saveSession(int minutes, const string& subject) {
    ofstream file("progress.txt", ios::app);
    if (!file) return false;

    file << getTodayDate() << "|" << minutes << "|" << subject << "\n";
    return file.good();
}

vector<SessionLog> loadSessions() {
    vector<SessionLog> sessions;
    ifstream file("progress.txt");
    string line;

    while (getline(file, line)) {
        size_t firstBar = line.find('|');
        if (firstBar == string::npos) continue;

        size_t secondBar = line.find('|', firstBar + 1);
        string date = "Legacy";
        string minuteText;
        string subject;

        if (secondBar == string::npos) {
            minuteText = line.substr(0, firstBar);
            subject = trim(line.substr(firstBar + 1));
        } else {
            date = trim(line.substr(0, firstBar));
            minuteText = line.substr(firstBar + 1, secondBar - firstBar - 1);
            subject = trim(line.substr(secondBar + 1));
        }

        int minutes;
        if (parseInt(minuteText, minutes) && minutes >= 1 &&
            minutes <= 180 && !subject.empty()) {
            SessionLog session;
            session.date = date;
            session.minutes = minutes;
            session.subject = subject;
            sessions.push_back(session);
        }
    }

    return sessions;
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

    cout << "\n--- YOUR TASKS (" << pending << " Pending, "
         << completed << " Completed) ---\n";
    cout << padRight("#", 4)
         << padRight("Task Name", 24)
         << padRight("Subject", 20)
         << padRight("Diff", 7)
         << padRight("Deadline", 12)
         << padRight("Priority", 10)
         << "Status\n";
    cout << "---------------------------------------------------------------------------------------\n";

    for (size_t i = 0; i < tasks.size(); i++) {
        string due = tasks[i].hasDeadline
            ? (tasks[i].daysLeft == 0 ? "Today" : to_string(tasks[i].daysLeft) + " days")
            : "None";

        cout << padRight(to_string(i + 1), 4)
             << padRight(tasks[i].name, 24)
             << padRight(tasks[i].subject, 20)
             << padRight(to_string(tasks[i].difficulty) + "/5", 7)
             << padRight(due, 12)
             << padRight(to_string(getPriority(tasks[i])) + "/10", 10)
             << (tasks[i].completed ? "Completed" : "Pending") << "\n";
    }
}

void addTask(vector<Task>& tasks) {
    Task task;

    cout << "\n--- ADD NEW TASK ---\n";
    task.name = readText("Enter task name: ");
    if (!cin) return;

    task.subject = readText("Enter subject name: ");
    if (!cin) return;

    task.difficulty = readInt("Difficulty (1-5): ", 1, 5);
    if (!cin) return;

    task.hasDeadline = readYesNo("Does this task have a deadline? (yes/no): ");
    if (!cin) return;

    if (task.hasDeadline) {
        task.daysLeft = readInt("Days until deadline (0 if due today): ", 0, 3650);
        if (!cin) return;
    } else {
        task.daysLeft = 0;
    }

    task.completed = false;
    tasks.push_back(task);

    if (saveTasks(tasks)) {
        cout << "\nTask added and saved. Priority: "
             << getPriority(task) << "/10\n";
    } else {
        cout << "\nTask added, but tasks.txt could not be saved.\n";
    }
}

void editTask(vector<Task>& tasks) {
    viewTasks(tasks);
    if (tasks.empty()) return;

    int number = readInt("\nEnter task number to edit (0 to cancel): ", 0, static_cast<int>(tasks.size()));
    if (!cin || number == 0) return;

    Task& task = tasks[number - 1];
    cout << "Press Enter to keep the current value.\n";

    string value;
    cout << "Task name [" << task.name << "]: ";
    if (!getline(cin, value)) return;
    value = trim(value);
    if (!value.empty() && value.find('|') == string::npos) task.name = value;

    cout << "Subject [" << task.subject << "]: ";
    if (!getline(cin, value)) return;
    value = trim(value);
    if (!value.empty() && value.find('|') == string::npos) task.subject = value;

    cout << "Difficulty [" << task.difficulty << "] (1-5): ";
    if (!getline(cin, value)) return;
    if (!trim(value).empty()) {
        try {
            size_t position = 0;
            int difficulty = stoi(trim(value), &position);
            if (position == trim(value).size() && difficulty >= 1 && difficulty <= 5) {
                task.difficulty = difficulty;
            }
        } catch (...) {
            cout << "Invalid difficulty. Keeping the previous value.\n";
        }
    }

    task.hasDeadline = readYesNo("Does this task have a deadline? (yes/no): ");
    if (!cin) return;

    if (task.hasDeadline) {
        task.daysLeft = readInt("Days until deadline (0 if due today): ", 0, 3650);
        if (!cin) return;
    } else {
        task.daysLeft = 0;
    }

    if (saveTasks(tasks)) cout << "Task updated successfully.\n";
    else cout << "Task updated, but tasks.txt could not be saved.\n";
}

void toggleTaskComplete(vector<Task>& tasks) {
    viewTasks(tasks);
    if (tasks.empty()) return;

    int number = readInt("\nEnter task number to change status (0 to cancel): ", 0, static_cast<int>(tasks.size()));
    if (!cin || number == 0) return;

    tasks[number - 1].completed = !tasks[number - 1].completed;

    if (saveTasks(tasks)) {
        cout << "Task marked as "
             << (tasks[number - 1].completed ? "completed.\n" : "pending.\n");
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
        int number = readInt("Enter task number to delete: ", 1, static_cast<int>(tasks.size()));
        if (!cin) return;
        tasks.erase(tasks.begin() + number - 1);
    } else {
        vector<Task> remaining;
        for (size_t i = 0; i < tasks.size(); i++) {
            if (!tasks[i].completed) remaining.push_back(tasks[i]);
        }
        tasks = remaining;
    }

    if (saveTasks(tasks)) cout << "Task list updated and saved.\n";
    else cout << "Task list changed, but tasks.txt could not be saved.\n";
}

void startFocusTimer(vector<Task>& tasks, int selectedIndex = -1, int defaultMinutes = 25) {
    string subject = "General Study";

    if (selectedIndex < 0 || selectedIndex >= static_cast<int>(tasks.size())) {
        vector<int> pending;
        cout << "\nSelect a task for this focus session:\n";
        cout << "0. General Study\n";

        for (size_t i = 0; i < tasks.size(); i++) {
            if (!tasks[i].completed) {
                pending.push_back(static_cast<int>(i));
                cout << pending.size() << ". " << tasks[i].name
                     << " - " << tasks[i].subject << "\n";
            }
        }

        if (!pending.empty()) {
            int pick = readInt("Choose task: ", 0, static_cast<int>(pending.size()));
            if (!cin) return;
            if (pick > 0) selectedIndex = pending[pick - 1];
        }
    }

    if (selectedIndex >= 0 && selectedIndex < static_cast<int>(tasks.size())) {
        subject = tasks[selectedIndex].subject;
    }

    int minutes = readIntWithDefault(
        "Focus duration in minutes (1-180) [press Enter for " +
        to_string(defaultMinutes) + "]: ",
        1, 180, defaultMinutes);
    if (!cin) return;

    int totalSeconds = minutes * 60;
    auto startTime = chrono::steady_clock::now();
    int lastElapsed = -1;

#ifdef _WIN32
    InterlockedExchange(&timerCancelled, 0);
    InterlockedExchange(&timerActive, 1);
#endif

    cout << "\nFocus session started for " << subject << ".\n";
    cout << "Press Ctrl+C to stop the timer and return to the main menu.\n\n";

    bool wasCancelled = false;

    while (true) {
#ifdef _WIN32
        if (InterlockedCompareExchange(&timerCancelled, 0, 0) == 1) {
            wasCancelled = true;
            break;
        }
#endif

        auto now = chrono::steady_clock::now();
        int elapsed = static_cast<int>(chrono::duration_cast<chrono::seconds>(now - startTime).count());
        if (elapsed >= totalSeconds) break;

        if (elapsed != lastElapsed) {
            lastElapsed = elapsed;
            int remaining = totalSeconds - elapsed;
            int percent = elapsed * 100 / totalSeconds;
            int filled = elapsed * 20 / totalSeconds;

            cout << "\r[" << string(filled, '#') << string(20 - filled, '-') << "] "
                 << percent << "% | Time left: "
                 << remaining / 60 << ":"
                 << (remaining % 60 < 10 ? "0" : "") << remaining % 60
                 << "   " << flush;
        }

        this_thread::sleep_for(chrono::milliseconds(200));
    }

#ifdef _WIN32
    if (InterlockedCompareExchange(&timerCancelled, 0, 0) == 1) {
        wasCancelled = true;
    }
    InterlockedExchange(&timerActive, 0);
    InterlockedExchange(&timerCancelled, 0);
#endif

    if (wasCancelled) {
        cout << "\n\nTimer stopped. This session was not saved.\n";
        cout << "Returning to the main menu...\n";
        return;
    }

    cout << "\r[####################] 100% | Time left: 0:00\n";
    cout << "\nFocus session completed.\n";

    if (saveSession(minutes, subject)) {
        cout << "Saved " << minutes << " minute(s) under " << subject << ".\n";
    } else {
        cout << "Could not save the session to progress.txt.\n";
    }

    if (selectedIndex >= 0 && selectedIndex < static_cast<int>(tasks.size())) {
        if (readYesNo("Mark this task as completed? (yes/no): ")) {
            tasks[selectedIndex].completed = true;
            if (saveTasks(tasks)) cout << "Task marked as completed.\n";
        }
    }
}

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

    // Selection sort: highest priority first, then nearest deadline.
    for (size_t i = 0; i < order.size(); i++) {
        size_t best = i;
        for (size_t j = i + 1; j < order.size(); j++) {
            const Task& current = tasks[order[j]];
            const Task& bestTask = tasks[order[best]];
            int currentPriority = getPriority(current);
            int bestPriority = getPriority(bestTask);

            int currentDays = current.hasDeadline ? current.daysLeft : 3651;
            int bestDays = bestTask.hasDeadline ? bestTask.daysLeft : 3651;

            if (currentPriority > bestPriority ||
                (currentPriority == bestPriority && currentDays < bestDays)) {
                best = j;
            }
        }
        int temp = order[i];
        order[i] = order[best];
        order[best] = temp;
    }

    double hours = readHours("\nAvailable study hours today (0.25-24): ", 0.25, 24.0);
    if (!cin) return;

    int availableMinutes = static_cast<int>(hours * 60.0 + 0.5);
    vector<int> timeSlots(order.size(), 0);
    int remainingMinutes = availableMinutes;
    vector<int> remainingTasks = order;

    while (remainingMinutes > 0 && !remainingTasks.empty()) {
        int priorityTotal = 0;
        for (size_t i = 0; i < remainingTasks.size(); i++) {
            priorityTotal += getPriority(tasks[remainingTasks[i]]);
        }

        int distributed = 0;
        for (size_t i = 0; i < remainingTasks.size(); i++) {
            int index = remainingTasks[i];
            int share = remainingMinutes * getPriority(tasks[index]) / priorityTotal;
            if (share < 1) share = 1;
            int room = 120 - timeSlots[index];
            int added = share < room ? share : room;
            if (added > remainingMinutes - distributed) {
                added = remainingMinutes - distributed;
            }
            timeSlots[index] += added;
            distributed += added;
            if (distributed >= remainingMinutes) break;
        }

        if (distributed == 0) break;
        remainingMinutes -= distributed;

        vector<int> active;
        for (size_t i = 0; i < remainingTasks.size(); i++) {
            if (timeSlots[remainingTasks[i]] < 120) active.push_back(remainingTasks[i]);
        }
        remainingTasks = active;
    }

    int allocatedMinutes = availableMinutes - remainingMinutes;

    cout << "\n--- YOUR RECOMMENDED STUDY PLAN ---\n";
    cout << "Available study time: " << formatTime(availableMinutes) << "\n";
    cout << "Maximum per task: 2 hours | Break between tasks: 10 minutes\n";
    cout << "Allocated study time: " << formatTime(allocatedMinutes) << "\n";
    if (remainingMinutes > 0) {
        cout << "Unallocated time: " << formatTime(remainingMinutes)
             << " (all pending tasks reached the 2-hour limit)\n";
    }

    for (size_t i = 0; i < order.size(); i++) {
        const Task& task = tasks[order[i]];
        cout << "\n" << i + 1 << ". " << task.name << " - " << task.subject
             << " [" << getPriorityLabel(task) << "]\n";
        cout << "   Priority: " << getPriority(task) << "/10 | Difficulty: "
             << task.difficulty << "/5 | Deadline: ";

        if (task.hasDeadline) cout << task.daysLeft << " day(s) left\n";
        else cout << "No deadline\n";

        cout << "   Recommended time: " << formatTime(timeSlots[i]) << "\n";
        if (i + 1 < order.size() && timeSlots[i] > 0) {
            cout << "   Then take a 10-minute break.\n";
        }
    }

    int firstTask = order[0];
    int recommendedBlock = timeSlots[0];
    if (recommendedBlock > 180) recommendedBlock = 180;

    if (recommendedBlock > 0) {
        if (readYesNo("\nStart focus timer for the first task now? (yes/no): ")) {
            startFocusTimer(tasks, firstTask, recommendedBlock);
        }
    } else {
        cout << "\nNo time was allocated to the first task, so the timer was not started.\n";
    }
}

void showProgress() {
    vector<SessionLog> sessions = loadSessions();
    if (sessions.empty()) {
        cout << "\nNo study sessions recorded yet. Run the focus timer first.\n";
        return;
    }

    int totalMinutes = 0;
    int todayMinutes = 0;
    int weekMinutes = 0;
    time_t now = time(nullptr);
    tm* localNow = localtime(&now);
    tm today = {};
    if (localNow != nullptr) today = *localNow;
    today.tm_hour = 0;
    today.tm_min = 0;
    today.tm_sec = 0;
    time_t todayStart = mktime(&today);
    time_t weekStart = todayStart - 6 * 24 * 60 * 60;
    vector<SubjectSummary> breakdown;

    for (size_t i = 0; i < sessions.size(); i++) {
        if (sessions[i].date != "Legacy") {
            tm sessionDate = {};
            int year, month, day;
            if (sscanf(sessions[i].date.c_str(), "%d-%d-%d", &year, &month, &day) == 3) {
                sessionDate.tm_year = year - 1900;
                sessionDate.tm_mon = month - 1;
                sessionDate.tm_mday = day;
                time_t sessionTime = mktime(&sessionDate);
                if (sessionTime >= todayStart && sessionTime < todayStart + 24 * 60 * 60) {
                    todayMinutes += sessions[i].minutes;
                }
                if (sessionTime >= weekStart && sessionTime < todayStart + 24 * 60 * 60) {
                    weekMinutes += sessions[i].minutes;
                }
            }
        }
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
            topSubject = breakdown[i].subject;
            topMinutes = breakdown[i].totalMinutes;
        }
    }

    cout << "\n--- YOUR STUDY PROGRESS ---\n";
    cout << "Completed focus sessions : " << sessions.size() << "\n";
    cout << "Total focused study time : " << formatTime(totalMinutes) << "\n";
    cout << "Focused time today       : " << formatTime(todayMinutes) << "\n";
    cout << "Focused time this week   : " << formatTime(weekMinutes) << "\n";
    cout << "Average session length   : "
         << formatTime(totalMinutes / static_cast<int>(sessions.size())) << "\n";
    cout << "Most studied subject     : " << topSubject
         << " (" << formatTime(topMinutes) << ")\n";

    cout << "\nTime by subject:\n";
    for (size_t i = 0; i < breakdown.size(); i++) {
        cout << "- " << breakdown[i].subject << ": "
             << formatTime(breakdown[i].totalMinutes) << "\n";
    }
}

bool exportProgressReport() {
    vector<SessionLog> sessions = loadSessions();
    if (sessions.empty()) {
        cout << "\nNo study sessions available to export.\n";
        return false;
    }

    vector<SubjectSummary> breakdown;
    int totalMinutes = 0;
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

    ofstream report("progress_report.txt");
    if (!report) {
        cout << "\nCould not create progress_report.txt.\n";
        return false;
    }

    report << "SMART STUDY TIME OPTIMIZER - PROGRESS REPORT\n";
    report << "Completed sessions: " << sessions.size() << "\n";
    report << "Total focused time: " << formatTime(totalMinutes) << "\n\n";
    report << "Time by subject:\n";
    for (size_t i = 0; i < breakdown.size(); i++) {
        report << "- " << breakdown[i].subject << ": "
               << formatTime(breakdown[i].totalMinutes) << "\n";
    }
    report.close();

    if (!report) {
        cout << "\nThe progress report could not be written completely.\n";
        return false;
    }
    cout << "\nProgress report exported to progress_report.txt.\n";
    return true;
}

int main() {
#ifdef _WIN32
    // Detach from the terminal that launched this program and open a new console window.
    FreeConsole();
    if (AllocConsole()) {
        freopen("CONIN$", "r", stdin);
        freopen("CONOUT$", "w", stdout);
        freopen("CONOUT$", "w", stderr);
        SetConsoleTitleA("Smart Study Time Optimizer");
        SetConsoleCtrlHandler(handleConsoleControl, TRUE);
        cin.clear();
        cout.clear();
        cerr.clear();
    }
#endif

    vector<Task> tasks = loadTasks();
    int choice = -1;

    cout << "=====================================\n";
    cout << "   SMART STUDY TIME OPTIMIZER\n";
    cout << "=====================================\n";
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
        cout << "9. Export progress report\n";
        cout << "0. Exit\n";

        choice = readInt("Choose an option: ", 0, 9);
        if (!cin) break;

        switch (choice) {
            case 1: addTask(tasks); break;
            case 2: viewTasks(tasks); break;
            case 3: editTask(tasks); break;
            case 4: generateStudyPlan(tasks); break;
            case 5: toggleTaskComplete(tasks); break;
            case 6: deleteTask(tasks); break;
            case 7: startFocusTimer(tasks); break;
            case 8: showProgress(); break;
            case 9: exportProgressReport(); break;
            case 0: cout << "Goodbye. Your data is saved.\n"; break;
        }
    } while (choice != 0 && cin);

    return 0;
}