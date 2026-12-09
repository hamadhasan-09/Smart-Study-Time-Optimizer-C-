#include "studyplanner.h"

#include <algorithm>

int StudyPlanner::priorityScore(const Task &task, const QDateTime &now)
{
    int score = 1;

    if (task.priority == "High")
        score = 3;
    else if (task.priority == "Medium")
        score = 2;

    if (task.hasDeadline) {
        QDateTime deadline = QDateTime::fromString(task.deadline, Qt::ISODate);

        if (deadline.isValid()) {
            qint64 secondsLeft = now.secsTo(deadline);

            if (secondsLeft <= 0)
                score += 4;
            else if (secondsLeft <= 24 * 60 * 60)
                score += 3;
            else if (secondsLeft <= 3 * 24 * 60 * 60)
                score += 2;
            else
                score += 1;
        }
    }

    return score;
}

std::vector<StudyPlanItem> StudyPlanner::createPlan(
    const std::vector<Task> &tasks,
    int availableHours,
    const QDateTime &now)
{
    std::vector<StudyPlanItem> plan;
    int totalScore = 0;

    for (int i = 0; i < static_cast<int>(tasks.size()); ++i) {
        if (tasks[i].completed)
            continue;

        StudyPlanItem item;
        item.taskIndex = i;
        item.priorityScore = priorityScore(tasks[i], now);
        plan.push_back(item);
        totalScore += item.priorityScore;
    }

    if (plan.empty() || totalScore == 0)
        return plan;

    if (availableHours < 1)
        availableHours = 1;
    if (availableHours > 12)
        availableHours = 12;

    int totalMinutes = availableHours * 60;
    int allocatedMinutes = 0;

    for (StudyPlanItem &item : plan) {
        item.suggestedMinutes = totalMinutes * item.priorityScore / totalScore;
        allocatedMinutes += item.suggestedMinutes;
    }

    int remainingMinutes = totalMinutes - allocatedMinutes;
    for (int i = 0; i < remainingMinutes; ++i)
        plan[i % plan.size()].suggestedMinutes++;

    std::sort(plan.begin(), plan.end(),
              [&tasks](const StudyPlanItem &first, const StudyPlanItem &second) {
        if (first.priorityScore != second.priorityScore)
            return first.priorityScore > second.priorityScore;

        const Task &firstTask = tasks[first.taskIndex];
        const Task &secondTask = tasks[second.taskIndex];

        if (firstTask.hasDeadline != secondTask.hasDeadline)
            return firstTask.hasDeadline;

        if (firstTask.hasDeadline && secondTask.hasDeadline) {
            QDateTime firstDate = QDateTime::fromString(firstTask.deadline, Qt::ISODate);
            QDateTime secondDate = QDateTime::fromString(secondTask.deadline, Qt::ISODate);

            if (firstDate.isValid() && secondDate.isValid() && firstDate != secondDate)
                return firstDate < secondDate;
        }

        return firstTask.name.toLower() < secondTask.name.toLower();
    });

    return plan;
}
