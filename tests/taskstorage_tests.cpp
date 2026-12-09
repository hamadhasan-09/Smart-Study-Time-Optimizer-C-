#include "../src/taskstorage.h"

#include <QCoreApplication>
#include <QDate>
#include <QFile>
#include <QTextStream>
#include <iostream>

static int failures = 0;

static void check(bool condition, const char *message)
{
    if (!condition) {
        std::cout << "FAIL: " << message << '\n';
        ++failures;
    }
}

static QString appFile(const QString &name)
{
    return QCoreApplication::applicationDirPath() + "/" + name;
}

static void removeTestFiles()
{
    QFile::remove(appFile("tasks.txt"));
    QFile::remove(appFile("progress.txt"));
    QFile::remove(appFile("settings.txt"));
    QFile::remove(appFile("deadline_reminders.txt"));
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    removeTestFiles();

    Task task;
    task.name = "Math | Review\nPart 2";
    task.subject = "Linear Algebra";
    task.priority = "High";
    task.hasDeadline = true;
    task.deadline = "2026-12-05T18:30:00";
    task.completed = true;

    check(TaskStorage::saveTasks({task}), "task file should save");
    std::vector<Task> loadedTasks = TaskStorage::loadTasks();

    check(loadedTasks.size() == 1, "one saved task should load");
    if (!loadedTasks.empty()) {
        check(loadedTasks[0].name == "Math / Review Part 2",
              "task fields should be cleaned before storage");
        check(loadedTasks[0].subject == "Linear Algebra",
              "subject should round-trip");
        check(loadedTasks[0].completed,
              "completed status should round-trip");
        check(loadedTasks[0].hasDeadline,
              "deadline enabled state should round-trip");
    }

    check(TaskStorage::saveSettings(45, true, 4, false, QTime(18, 30), "2026-12-02"),
          "valid settings should save");
    check(TaskStorage::loadFocusMinutes() == 45,
          "focus minutes should round-trip");
    check(TaskStorage::loadNotificationsEnabled(),
          "notification setting should round-trip");
    check(TaskStorage::loadDailyStudyHours() == 4,
          "daily study hours should round-trip");
    check(!TaskStorage::loadDailyReminderEnabled(),
          "daily reminder enabled state should round-trip");
    check(TaskStorage::loadDailyReminderTime() == QTime(18, 30),
          "daily reminder time should round-trip");
    check(TaskStorage::loadLastDailyReminderDate() == "2026-12-02",
          "last daily reminder date should round-trip");
    check(!TaskStorage::saveSettings(2, true, 4, true, QTime(9, 0), ""),
          "invalid focus duration should be rejected");

    // Older installations only stored focus minutes and notification state.
    {
        QFile file(appFile("settings.txt"));
        check(file.open(QIODevice::WriteOnly | QIODevice::Text),
              "legacy settings fixture should open");
        QTextStream stream(&file);
        stream << "30 0\n";
    }
    check(TaskStorage::loadFocusMinutes() == 30,
          "legacy focus duration should load");
    check(!TaskStorage::loadNotificationsEnabled(),
          "legacy notification setting should load");
    check(TaskStorage::loadDailyStudyHours() == 3,
          "legacy settings should receive default daily hours");
    check(TaskStorage::loadDailyReminderEnabled(),
          "legacy settings should receive default daily reminder");
    check(TaskStorage::loadDailyReminderTime() == QTime(9, 0),
          "legacy settings should receive default reminder time");

    QSet<QString> reminderKeys;
    reminderKeys.insert("Math / Review|Linear Algebra|2026-12-05T18:30:00");
    check(TaskStorage::saveRemindedDeadlines(reminderKeys),
          "deadline reminder history should save");
    check(TaskStorage::loadRemindedDeadlines() == reminderKeys,
          "deadline reminder history should survive reload");

    // Corrupt progress lines must not create bogus or negative study time.
    {
        QFile file(appFile("progress.txt"));
        check(file.open(QIODevice::WriteOnly | QIODevice::Text),
              "progress fixture should open");
        QTextStream stream(&file);
        stream << "2026-12-02|Bad value|20abc\n";
        stream << "2026-12-02|Negative| -5\n";
        stream << "2026-12-02|Valid|45\n";
    }

    std::vector<StudySession> sessions = TaskStorage::loadSessions();
    check(sessions.size() == 1,
          "invalid progress lines should be ignored");
    if (!sessions.empty()) {
        check(sessions[0].taskName == "Valid" && sessions[0].minutes == 45,
              "valid progress data should still load");
    }

    StudySession invalidSession;
    invalidSession.date = "2026-12-02";
    invalidSession.taskName = "Invalid";
    invalidSession.minutes = 0;
    check(!TaskStorage::addSession(invalidSession),
          "zero-minute focus sessions should not be saved");

    removeTestFiles();

    if (failures == 0) {
        std::cout << "All task storage tests passed.\n";
        return 0;
    }

    std::cout << failures << " task storage test(s) failed.\n";
    return 1;
}
