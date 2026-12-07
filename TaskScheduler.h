#ifndef TASK_SCHEDULER_H
#define TASK_SCHEDULER_H

#include <string>
#include <utility>
#include <vector>

struct TaskScheduleResult
{
    std::vector<int> taskOrder;
    bool cycleDetected;
};

class TaskScheduler
{
public:
    TaskScheduleResult run(
        const std::vector<std::string> &tasks,
        const std::vector<std::pair<int, int>> &dependencies);
};

#endif
