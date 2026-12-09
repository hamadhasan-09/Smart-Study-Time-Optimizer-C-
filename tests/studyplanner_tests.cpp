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

    Task overdueTask;
    overdueTask.name = "Finish mathematics work";
    overdueTask.subject = "Linear Algebra";
    overdueTask.priority = "Low";
    overdueTask.hasDeadline = true;
    overdueTask.deadline = now.addSecs(-60 * 60).toString(Qt::ISODate);

    Task completedTask;
    completedTask.name = "Old assignment";
    completedTask.subject = "English";
    completedTask.priority = "High";
    completedTask.completed = true;

    std::vector<Task> tasks = {
        highPriority, urgentTask, overdueTask, completedTask
    };

    int failures = 0;

    std::vector<StudyPlanItem> plan =
        StudyPlanner::createPlan(tasks, 3, now);

    if (plan.size() != 3) {
        std::cout << "FAIL: completed tasks should not appear in today's plan\n";
        ++failures;
    }

    if (plan.empty() || plan.front().taskIndex != 2) {
        std::cout << "FAIL: an overdue task should receive the highest priority\n";
        ++failures;
    }

    int totalMinutes = 0;
    for (const StudyPlanItem &item : plan) {
        totalMinutes += item.suggestedMinutes;

        if (item.suggestedMinutes < 0) {
            std::cout << "FAIL: a task cannot receive negative study time\n";
            ++failures;
        }
    }

    if (totalMinutes != 180) {
        std::cout << "FAIL: allocated minutes should equal the selected 3 hours\n";
        ++failures;
    }

    std::vector<StudyPlanItem> oneHourPlan =
        StudyPlanner::createPlan(tasks, 0, now);

    int oneHourTotal = 0;
    for (const StudyPlanItem &item : oneHourPlan)
        oneHourTotal += item.suggestedMinutes;

    if (oneHourTotal != 60) {
        std::cout << "FAIL: the minimum study time should be one hour\n";
        ++failures;
    }

    std::vector<StudyPlanItem> maximumPlan =
        StudyPlanner::createPlan(tasks, 99, now);

    int maximumTotal = 0;
    for (const StudyPlanItem &item : maximumPlan)
        maximumTotal += item.suggestedMinutes;

    if (maximumTotal != 720) {
        std::cout << "FAIL: daily study time should be capped at 12 hours\n";
        ++failures;
    }

    if (!StudyPlanner::createPlan({}, 3, now).empty()) {
        std::cout << "FAIL: an empty task list should produce an empty plan\n";
        ++failures;
    }

    std::vector<Task> completedOnly = {completedTask};
    if (!StudyPlanner::createPlan(completedOnly, 3, now).empty()) {
        std::cout << "FAIL: a plan should be empty when every task is complete\n";
        ++failures;
    }

    if (failures == 0) {
        std::cout << "All study planner tests passed.\n";
        return 0;
    }

    std::cout << failures << " study planner test(s) failed.\n";
    return 1;
}
