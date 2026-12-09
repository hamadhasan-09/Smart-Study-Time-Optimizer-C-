#include "../src/taskdialog.h"

#include <QApplication>
#include <QDate>
#include <QTime>
#include <QDateTimeEdit>
#include <QLineEdit>
#include <iostream>

static int failures = 0;

static void check(bool condition, const char *message)
{
    if (!condition) {
        std::cout << "FAIL: " << message << '\n';
        ++failures;
    }
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    Task emptyTask;
    TaskDialog newDialog(nullptr, &emptyTask);
    check(!newDialog.hasValidInput(),
          "blank task name and subject should fail validation");

    QLineEdit *nameEdit = newDialog.findChild<QLineEdit *>("taskNameEdit");
    QLineEdit *subjectEdit = newDialog.findChild<QLineEdit *>("taskSubjectEdit");
    check(nameEdit != nullptr && subjectEdit != nullptr,
          "task input controls should be available");

    if (nameEdit && subjectEdit) {
        nameEdit->setText("  Revise Chapter 2  ");
        subjectEdit->setText("  Applied Physics  ");
        check(newDialog.hasValidInput(),
              "non-empty task name and subject should pass validation");
        Task result = newDialog.getTask();
        check(result.name == "Revise Chapter 2",
              "task name should be trimmed");
        check(result.subject == "Applied Physics",
              "subject should be trimmed");
        check(!result.hasDeadline && result.deadline.isEmpty(),
              "No deadline should not store a date");
    }

    Task overdueTask;
    overdueTask.name = "Old assignment";
    overdueTask.subject = "Mathematics";
    overdueTask.priority = "High";
    overdueTask.hasDeadline = true;
    QDateTime oldDateTime(QDate(2024, 1, 15), QTime(16, 45));
    overdueTask.deadline = oldDateTime.toString(Qt::ISODate);

    TaskDialog editDialog(nullptr, &overdueTask);
    QDateTimeEdit *deadlineEdit =
        editDialog.findChild<QDateTimeEdit *>("taskDeadlineEdit");

    check(deadlineEdit != nullptr, "deadline editor should be available");
    if (deadlineEdit) {
        Task result = editDialog.getTask();
        QDateTime saved = QDateTime::fromString(result.deadline, Qt::ISODate);
        check(saved == oldDateTime,
              "editing an overdue task should preserve its original deadline");
    }

    if (failures == 0) {
        std::cout << "All task dialog tests passed.\n";
        return 0;
    }

    std::cout << failures << " task dialog test(s) failed.\n";
    return 1;
}
