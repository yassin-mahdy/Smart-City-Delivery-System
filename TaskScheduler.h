#ifndef TASK_SCHEDULER_H
#define TASK_SCHEDULER_H

#include <string>
#include <utility>
#include <vector>

struct TaskScheduleResult {
    std::vector<int> taskOrder; // Task indices in a valid execution order.
    bool cycleDetected;
};

class TaskScheduler {
public:
    // Each dependency (u, v) means task u must finish before task v.
    // Task indices refer to positions in the tasks vector.
    TaskScheduleResult run(
        const std::vector<std::string>& tasks,
        const std::vector<std::pair<int, int> >& dependencies
    );
};

#endif
