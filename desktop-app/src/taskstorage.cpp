#include "taskstorage.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDate>
#include <QSaveFile>
#include <QTextStream>
#include <QTime>
#include <fstream>
#include <sstream>
#include <string>

QString TaskStorage::filePath(const QString &fileName)
{
    return QCoreApplication::applicationDirPath() + "/" + fileName;
}

QString TaskStorage::cleanField(const QString &value)
{
    QString result = value;
    result.replace("|", "/");
    result.replace("\n", " ");
    result.replace("\r", " ");
    return result;
}

std::vector<Task> TaskStorage::loadTasks()
{
    std::vector<Task> tasks;
    std::ifstream file(filePath("tasks.txt").toStdString());

    if (!file.is_open())
        return tasks;

    std::string line;
    while (std::getline(file, line))
    {
        std::stringstream stream(line);
        std::string name, subject, priority, hasDeadline, deadline, completed;

        if (!std::getline(stream, name, '|')) continue;
        if (!std::getline(stream, subject, '|')) continue;
        if (!std::getline(stream, priority, '|')) continue;
        if (!std::getline(stream, hasDeadline, '|')) continue;
        if (!std::getline(stream, deadline, '|')) continue;
        if (!std::getline(stream, completed, '|')) continue;

        Task task;
        task.name = QString::fromUtf8(name.c_str());
        task.subject = QString::fromUtf8(subject.c_str());
        task.priority = QString::fromUtf8(priority.c_str());
        task.hasDeadline = (hasDeadline == "1");
        task.deadline = QString::fromUtf8(deadline.c_str());
        task.completed = (completed == "1");
        tasks.push_back(task);
    }

    return tasks;
}

bool TaskStorage::saveTasks(const std::vector<Task> &tasks)
{
    QSaveFile file(filePath("tasks.txt"));
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    QTextStream stream(&file);
    for (const Task &task : tasks) {
        stream << cleanField(task.name) << '|'
               << cleanField(task.subject) << '|'
               << cleanField(task.priority) << '|'
               << (task.hasDeadline ? "1" : "0") << '|'
               << cleanField(task.deadline) << '|'
               << (task.completed ? "1" : "0") << '\n';
    }

    if (stream.status() != QTextStream::Ok) {
        file.cancelWriting();
        return false;
    }

    return file.commit();
}

std::vector<StudySession> TaskStorage::loadSessions()
{
    std::vector<StudySession> sessions;
    std::ifstream file(filePath("progress.txt").toStdString());

    if (!file.is_open())
        return sessions;

    std::string line;
    while (std::getline(file, line))
    {
        std::stringstream stream(line);
        std::string date, taskName, minutesText;

        if (!std::getline(stream, date, '|')) continue;
        if (!std::getline(stream, taskName, '|')) continue;
        if (!std::getline(stream, minutesText, '|')) continue;

        try
        {
            StudySession session;
            size_t parsedCharacters = 0;
            int minutes = std::stoi(minutesText, &parsedCharacters);
            if (parsedCharacters != minutesText.size() || minutes < 1 || minutes > 180)
                continue;

            StudySession session;
            session.date = QString::fromUtf8(date.c_str());
            session.taskName = QString::fromUtf8(taskName.c_str());
            session.minutes = minutes;
            sessions.push_back(session);
        }
        catch (...)
        {
            // Ignore a damaged progress line and continue reading the file.
        }
    }

    return sessions;
}

bool TaskStorage::addSession(const StudySession &session)
{
    if (session.minutes < 1 || session.minutes > 180 ||
        session.taskName.trimmed().isEmpty() ||
        !QDate::fromString(session.date, Qt::ISODate).isValid())
        return false;

    std::ofstream file(filePath("progress.txt").toStdString(), std::ios::app);
    if (!file.is_open())
        return false;

    file << cleanField(session.date).toUtf8().toStdString() << '|'
         << cleanField(session.taskName).toUtf8().toStdString() << '|'
         << session.minutes << '\n';

    return file.good();
}

int TaskStorage::loadFocusMinutes()
{
    std::ifstream file(filePath("settings.txt").toStdString());
    int minutes = 25;
    int notifications = 1;

    if (file.is_open())
        file >> minutes >> notifications;

    if (minutes < 5 || minutes > 180)
        minutes = 25;

    return minutes;
}

bool TaskStorage::loadNotificationsEnabled()
{
    std::ifstream file(filePath("settings.txt").toStdString());
    int minutes = 25;
    int notifications = 1;

    if (file.is_open())
        file >> minutes >> notifications;

    return notifications != 0;
}

int TaskStorage::loadDailyStudyHours()
{
    std::ifstream file(filePath("settings.txt").toStdString());
    int minutes = 25;
    int notifications = 1;
    int hours = 3;

    if (file.is_open()) {
        file >> minutes >> notifications;
        if (!(file >> hours))
            hours = 3;
    }

    if (hours < 1 || hours > 12)
        hours = 3;

    return hours;
}

bool TaskStorage::loadDailyReminderEnabled()
{
    std::ifstream file(filePath("settings.txt").toStdString());
    int minutes = 25;
    int notifications = 1;
    int hours = 3;
    int enabled = 1;

    if (file.is_open()) {
        file >> minutes >> notifications;
        if (!(file >> hours >> enabled))
            return true;
    }

    return enabled != 0;
}

QTime TaskStorage::loadDailyReminderTime()
{
    std::ifstream file(filePath("settings.txt").toStdString());
    int minutes = 25;
    int notifications = 1;
    int hours = 3;
    int enabled = 1;
    int hour = 9;
    int minute = 0;

    if (file.is_open()) {
        file >> minutes >> notifications;
        if (!(file >> hours >> enabled >> hour >> minute))
            return QTime(9, 0);
    }

    QTime reminderTime(hour, minute);
    return reminderTime.isValid() ? reminderTime : QTime(9, 0);
}

QString TaskStorage::loadLastDailyReminderDate()
{
    std::ifstream file(filePath("settings.txt").toStdString());
    int minutes = 25;
    int notifications = 1;
    int hours = 3;
    int enabled = 1;
    int hour = 9;
    int minute = 0;
    std::string date;

    if (file.is_open() &&
        (file >> minutes >> notifications >> hours >> enabled >> hour >> minute >> date)) {
        return QString::fromStdString(date);
    }

    return "";
}

QSet<QString> TaskStorage::loadRemindedDeadlines()
{
    QSet<QString> keys;
    std::ifstream file(filePath("deadline_reminders.txt").toStdString());

    if (!file.is_open())
        return keys;

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty())
            keys.insert(QString::fromUtf8(line.c_str()));
    }

    return keys;
}

bool TaskStorage::saveRemindedDeadlines(const QSet<QString> &keys)
{
    QSaveFile file(filePath("deadline_reminders.txt"));
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    QTextStream stream(&file);
    for (const QString &key : keys)
        stream << key << '\n';

    if (stream.status() != QTextStream::Ok) {
        file.cancelWriting();
        return false;
    }

    return file.commit();
}

bool TaskStorage::saveSettings(int focusMinutes, bool notificationsEnabled,
                               int dailyStudyHours, bool dailyReminderEnabled,
                               const QTime &dailyReminderTime,
                               const QString &lastDailyReminderDate)
{
    if (focusMinutes < 5 || focusMinutes > 180 ||
        dailyStudyHours < 1 || dailyStudyHours > 12 ||
        !dailyReminderTime.isValid())
        return false;

    QSaveFile file(filePath("settings.txt"));
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    QTextStream stream(&file);
    stream << focusMinutes << ' '
           << (notificationsEnabled ? 1 : 0) << ' '
           << dailyStudyHours << ' '
           << (dailyReminderEnabled ? 1 : 0) << ' '
           << dailyReminderTime.hour() << ' '
           << dailyReminderTime.minute() << ' '
           << lastDailyReminderDate << '\n';

    if (stream.status() != QTextStream::Ok) {
        file.cancelWriting();
        return false;
    }

    return file.commit();
}
