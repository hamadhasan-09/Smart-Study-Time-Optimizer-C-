#ifndef STUDYPLANNER_H
#define STUDYPLANNER_H

#include "task.h"
#include <QDateTime>
#include <vector>

struct StudyPlanItem
{
    int taskIndex = -1;
    int priorityScore = 0;
    int suggestedMinutes = 0;
};

class StudyPlanner
{
public:
    static int priorityScore(const Task &task, const QDateTime &now);
    static std::vector<StudyPlanItem> createPlan(
        const std::vector<Task> &tasks,
        int availableHours,
        const QDateTime &now);
};

#endif // STUDYPLANNER_H
