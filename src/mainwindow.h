#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "task.h"
#include <QMainWindow>
#include <QSet>
#include <QTime>
#include <QTimer>
#include <vector>

class QLabel;
class QListWidget;
class QPushButton;
class QStackedWidget;
class QTableWidget;
class QComboBox;
class QProgressBar;
class QSpinBox;
class QCheckBox;
class QTimeEdit;
class QSystemTrayIcon;

class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    std::vector<Task> tasks;
    std::vector<StudySession> sessions;
    QString activeFocusTaskName;

    QTimer *studyTimer;
    QTimer *reminderTimer;
    QSystemTrayIcon *trayIcon;

    int remainingSeconds;
    bool timerRunning;
    int focusMinutes;
    bool notificationsEnabled;
    int dailyStudyHours;
    bool dailyReminderEnabled;
    QTime dailyReminderTime;
    QString lastDailyReminderDate;
    QSet<QString> remindedDeadlines;

    QStackedWidget *pageStack;
    QPushButton *dashboardNav;
    QPushButton *tasksNav;
    QPushButton *focusNav;
    QPushButton *progressNav;
    QPushButton *settingsNav;

    QLabel *recommendedTaskLabel;
    QLabel *dashboardProgressLabel;
    QProgressBar *dashboardProgressBar;
    QListWidget *dashboardTaskList;

    QTableWidget *taskTable;

    QLabel *timerLabel;
    QComboBox *focusTaskCombo;
    QPushButton *startPauseButton;

    QLabel *completedCountLabel;
    QLabel *pendingCountLabel;
    QLabel *totalStudyTimeLabel;
    QListWidget *sessionList;

    QSpinBox *focusMinutesSpin;
    QSpinBox *dailyStudyHoursSpin;
    QCheckBox *notificationsCheck;
    QCheckBox *dailyReminderCheck;
    QTimeEdit *dailyReminderTimeEdit;

    QWidget *createDashboardPage();
    QWidget *createTasksPage();
    QWidget *createFocusPage();
    QWidget *createProgressPage();
    QWidget *createSettingsPage();

    void changePage(int pageIndex);
    void refreshAll();
    void refreshDashboard();
    void refreshTaskTable();
    void refreshFocusTasks();
    void refreshProgress();
    int recommendedTaskIndex() const;
    int selectedTaskIndex() const;
    void addTask();
    void editTask();
    void deleteTask();
    void markTaskComplete();
    bool saveTasks();
    void updateTimerLabel();
    void startOrPauseTimer();
    void resetTimer();
    void timerTick();
    void finishStudySession();
    void saveSettings();
    void checkReminders();
    void sendNotification(const QString &title, const QString &message);
};

#endif // MAINWINDOW_H
