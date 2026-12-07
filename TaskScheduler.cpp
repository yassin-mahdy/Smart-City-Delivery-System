#include "TaskScheduler.h"
#include <queue>

using namespace std;

TaskScheduleResult TaskScheduler::run(
    const vector<string> &tasks,
    const vector<pair<int, int>> &dependencies)
{
    TaskScheduleResult result;

    int n = tasks.size();

    vector<vector<int>> adj(n);

    vector<int> indegree(n, 0);

    for (int i = 0; i < dependencies.size(); i++)
    {
        int u = dependencies[i].first;
        int v = dependencies[i].second;

        adj[u].push_back(v);
        indegree[v]++;
    }

    // Create queue and start with tasks with indegree 0
    queue<int> q;

    for (int i = 0; i < n; i++)
    {
        if (indegree[i] == 0)
        {
            q.push(i);
        }
    }

    // Kahn's algorithm
    while (!q.empty())
    {
        int current = q.front();
        q.pop();

        result.taskOrder.push_back(current);

        // Visit neighbors
        for (int i = 0; i < adj[current].size(); i++)
        {
            int neighbor = adj[current][i];

            indegree[neighbor]--;

            if (indegree[neighbor] == 0)
            {
                q.push(neighbor);
            }
        }
    }

    // Check for cycle
    if (result.taskOrder.size() != n)
    {
        result.cycleDetected = true;
        result.taskOrder.clear();
    }
    else
    {
        result.cycleDetected = false;
    }

    return result;
}
