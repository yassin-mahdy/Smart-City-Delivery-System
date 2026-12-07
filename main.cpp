
#include <iostream>
#include <vector>
#include <string>
#include <map>

#include "GraphTypes.h"
#include "Dijkstra.h"
#include "FloydWarshall.h"
#include "MinimumSpanningTree.h"
#include "TaskScheduler.h"
#include "Knapsack.h"

using namespace std;

// ================= MENU =================

void displayMenu()
{
    cout << "\n===== Smart City Delivery System =====\n";
    cout << "1. Shortest Path Optimization (Dijkstra + Floyd-Warshall)\n";
    cout << "2. Minimum-Cost Infrastructure (Kruskal)\n";
    cout << "3. Task Scheduling (Kahn's Algorithm)\n";
    cout << "4. Vehicle Loading (0/1 Knapsack)\n";
    cout << "0. Exit\n";
    cout << "Choose an option: ";
}

// ================= GRAPH INPUT =================

bool readGraph(RoadGraph &graph, map<string, int> &locationIndex)
{

    int n, m;

    cout << "Enter number of locations and roads: ";
    cin >> n >> m;

    if (n <= 0 || m < 0)
    {
        cout << "Invalid graph size.\n";
        return false;
    }

    cout << "Enter location names:\n";

    for (int i = 0; i < n; i++)
    {
        string name;
        cin >> name;

        if (locationIndex.count(name))
        {
            cout << "Duplicate location name.\n";
            return false;
        }

        graph.locationNames.push_back(name);
        locationIndex[name] = i;
    }

    graph.adjacencyList.resize(n);

    cout << "Enter roads (from to cost):\n";

    for (int i = 0; i < m; i++)
    {
        string from, to;
        int cost;

        cin >> from >> to >> cost;

        if (!locationIndex.count(from) ||
            !locationIndex.count(to) || cost < 0)
        {
            cout << "Invalid road or cost.\n";
            return false;
        }

        int u = locationIndex[from];
        int v = locationIndex[to];

        Edge edge;
        edge.from = u;
        edge.to = v;
        edge.weight = cost;

        graph.edges.push_back(edge);

        // Roads are undirected
        graph.adjacencyList[u].push_back(make_pair(v, cost));
        graph.adjacencyList[v].push_back(make_pair(u, cost));
    }

    return true;
}

// ================= 1. SHORTEST PATH OPTIMIZATION =================

void runShortestPathOptimization()
{

    RoadGraph graph;
    map<string, int> locationIndex;

    if (!readGraph(graph, locationIndex))
        return;

    string warehouse, destination;

    cout << "Enter warehouse and destination: ";
    cin >> warehouse >> destination;

    if (!locationIndex.count(warehouse) ||
        !locationIndex.count(destination))
    {
        cout << "Invalid location name.\n";
        return;
    }

    int source = locationIndex[warehouse];
    int target = locationIndex[destination];

    // -------- DIJKSTRA --------

    Dijkstra dijkstra;

    DijkstraResult dijkstraResult =
        dijkstra.run(graph, source, target);

    cout << "\nDijkstra from " << warehouse << ":\n";

    for (int i = 0; i < graph.locationNames.size(); i++)
    {
        cout << graph.locationNames[i] << ": ";

        if (dijkstraResult.distances[i] == INF)
            cout << "INF";
        else
            cout << dijkstraResult.distances[i];

        cout << "   ";
    }

    cout << "\n";

    if (dijkstraResult.pathExists)
    {
        cout << "Path to " << destination << ": ";

        for (int i = 0; i < dijkstraResult.path.size(); i++)
        {
            cout << graph.locationNames[dijkstraResult.path[i]];

            if (i != dijkstraResult.path.size() - 1)
                cout << " -> ";
        }

        cout << "\nTotal cost: "
             << dijkstraResult.distances[target] << "\n";
    }
    else
    {
        cout << "Path to " << destination << ": No path\n";
    }

    // -------- FLOYD-WARSHALL --------

    FloydWarshall floydWarshall;

    vector<vector<int>> matrix =
        floydWarshall.run(graph);

    cout << "\nFloyd-Warshall matrix:\n";

    cout << "      ";

    for (int i = 0; i < graph.locationNames.size(); i++)
        cout << graph.locationNames[i] << "   ";

    cout << "\n";

    for (int i = 0; i < graph.locationNames.size(); i++)
    {
        cout << graph.locationNames[i] << "     ";

        for (int j = 0; j < graph.locationNames.size(); j++)
        {
            if (matrix[i][j] == INF)
                cout << "INF";
            else
                cout << matrix[i][j];

            cout << "   ";
        }

        cout << "\n";
    }
}

// ================= 2. MINIMUM SPANNING TREE =================

void runMinimumSpanningTree()
{

    RoadGraph graph;
    map<string, int> locationIndex;

    if (!readGraph(graph, locationIndex))
        return;

    MinimumSpanningTree mst;

    MSTResult result = mst.run(graph);

    if (!result.spanningTreeExists)
    {
        cout << "\nNo spanning tree exists.\n";
        cout << "The network is disconnected.\n";
        return;
    }

    cout << "\nSelected MST edges:\n";

    for (int i = 0; i < result.selectedEdges.size(); i++)
    {
        Edge edge = result.selectedEdges[i];

        cout << graph.locationNames[edge.from]
             << " - "
             << graph.locationNames[edge.to]
             << " : "
             << edge.weight << "\n";
    }

    cout << "Total installation cost: "
         << result.totalCost << "\n";
}

// ================= 3. TASK SCHEDULING =================

void runTaskScheduler()
{

    int n, m;

    cout << "\nEnter number of tasks and dependencies: ";
    cin >> n >> m;

    if (n <= 0 || m < 0)
    {
        cout << "Invalid input.\n";
        return;
    }

    vector<string> tasks;
    map<string, int> taskIndex;

    cout << "Enter task names:\n";

    for (int i = 0; i < n; i++)
    {
        string name;
        cin >> name;

        if (taskIndex.count(name))
        {
            cout << "Duplicate task name.\n";
            return;
        }

        tasks.push_back(name);
        taskIndex[name] = i;
    }

    vector<pair<int, int>> dependencies;

    cout << "Enter dependencies (U V):\n";
    cout << "U must finish before V.\n";

    for (int i = 0; i < m; i++)
    {
        string from, to;
        cin >> from >> to;

        if (!taskIndex.count(from) || !taskIndex.count(to))
        {
            cout << "Invalid task name.\n";
            return;
        }

        dependencies.push_back(
            make_pair(taskIndex[from], taskIndex[to]));
    }

    TaskScheduler scheduler;

    TaskScheduleResult result =
        scheduler.run(tasks, dependencies);

    if (result.cycleDetected)
    {
        cout << "\nCycle detected.\n";
        cout << "No valid execution order exists.\n";
        return;
    }

    cout << "\nValid execution order:\n";

    for (int i = 0; i < result.taskOrder.size(); i++)
    {
        cout << tasks[result.taskOrder[i]];

        if (i != result.taskOrder.size() - 1)
            cout << " -> ";
    }

    cout << "\n";
}

// ================= 4. VEHICLE LOADING =================

void runKnapsack()
{

    int n, capacity;

    cout << "\nEnter number of orders and truck capacity: ";
    cin >> n >> capacity;

    if (n < 0 || capacity < 0)
    {
        cout << "Invalid input.\n";
        return;
    }

    vector<Order> orders;

    cout << "Enter orders (ID Weight Profit):\n";

    for (int i = 0; i < n; i++)
    {
        Order order;

        cin >> order.id >> order.weight >> order.profit;

        if (order.weight <= 0 || order.profit < 0)
        {
            cout << "Invalid order information.\n";
            return;
        }

        orders.push_back(order);
    }

    Knapsack knapsack;

    KnapsackResult result =
        knapsack.run(orders, capacity);

    cout << "\nSelected orders: ";

    if (result.selectedOrderIndices.empty())
    {
        cout << "None";
    }
    else
    {
        for (int i = 0; i < result.selectedOrderIndices.size(); i++)
        {
            cout << orders[result.selectedOrderIndices[i]].id << " ";
        }
    }

    cout << "\nTotal weight: " << result.totalWeight;
    cout << "\nMaximum profit: " << result.maximumProfit << "\n";
}

// ================= MAIN =================

int main()
{

    int choice;

    do
    {
        displayMenu();
        cin >> choice;

        switch (choice)
        {
        case 1:
            runShortestPathOptimization();
            break;

        case 2:
            runMinimumSpanningTree();
            break;

        case 3:
            runTaskScheduler();
            break;

        case 4:
            runKnapsack();
            break;

        case 0:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
