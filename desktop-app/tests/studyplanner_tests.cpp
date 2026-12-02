#include "../src/studyplanner.h"

#include <iostream>

int main()
{
    QDateTime now(QDate(2026, 12, 2), QTime(10, 0));

    Task highPriority;
    highPriority.name = "Review programming";
    highPriority.subject = "Computer Programming";
    highPriority.priority = "High";

    Task urgentTask;
    urgentTask.name = "Submit physics assignment";
    urgentTask.subject = "Applied Physics";
    urgentTask.priority = "Low";
    urgentTask.hasDeadline = true;
    urgentTask.deadline = now.addSecs(12 * 60 * 60).toString(Qt::ISODate);

    Task completedTask;
    completedTask.name = "Old assignment";
    completedTask.subject = "English";
    completedTask.priority = "High";
    completedTask.completed = true;

    std::vector<Task> tasks = {highPriority, urgentTask, completedTask};
    std::vector<StudyPlanItem> plan = StudyPlanner::createPlan(tasks, 3, now);

    int failures = 0;

    if (plan.size() != 2) {
        std::cout << "FAIL: completed tasks should not appear in today's plan\n";
        ++failures;
    }

    if (plan.empty() || plan.front().taskIndex != 1) {
        std::cout << "FAIL: a near deadline should increase task priority\n";
        ++failures;
    }

    int totalMinutes = 0;
    for (const StudyPlanItem &item : plan)
        totalMinutes += item.suggestedMinutes;

    if (totalMinutes != 180) {
        std::cout << "FAIL: allocated minutes should equal the available study time\n";
        ++failures;
    }

    if (!StudyPlanner::createPlan({}, 3, now).empty()) {
        std::cout << "FAIL: an empty task list should produce an empty plan\n";
        ++failures;
    }

    if (failures == 0) {
        std::cout << "All study planner tests passed.\n";
        return 0;
    }

    return 1;
}
