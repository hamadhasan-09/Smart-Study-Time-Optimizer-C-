#ifndef TASKSTORAGE_H
#define TASKSTORAGE_H

#include "task.h"
#include <QTime>
#include <QSet>
#include <vector>

class TaskStorage
{
public:
    static std::vector<Task> loadTasks();
    static bool saveTasks(const std::vector<Task> &tasks);

    static std::vector<StudySession> loadSessions();
    static bool addSession(const StudySession &session);

    static int loadFocusMinutes();
    static bool loadNotificationsEnabled();
    static int loadDailyStudyHours();
    static bool loadDailyReminderEnabled();
    static QTime loadDailyReminderTime();
    static QString loadLastDailyReminderDate();

    static QSet<QString> loadRemindedDeadlines();
    static bool saveRemindedDeadlines(const QSet<QString> &keys);

    static bool saveSettings(int focusMinutes, bool notificationsEnabled,
                             int dailyStudyHours, bool dailyReminderEnabled,
                             const QTime &dailyReminderTime,
                             const QString &lastDailyReminderDate);

private:
    static QString filePath(const QString &fileName);
    static QString cleanField(const QString &value);
};

#endif // TASKSTORAGE_H
