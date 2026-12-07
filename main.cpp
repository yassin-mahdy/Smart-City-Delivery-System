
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
    cout << "\n========== SMART CITY DELIVERY SYSTEM ==========\n";
    cout << "1. Dijkstra - Shortest Path\n";
    cout << "2. Floyd-Warshall - All Pairs Shortest Paths\n";
    cout << "3. Minimum Spanning Tree - Kruskal\n";
    cout << "4. Task Scheduling - Topological Sorting\n";
    cout << "5. Vehicle Loading - 0/1 Knapsack\n";
    cout << "0. Exit\n";
    cout << "Choose an option: ";
}

// ================= GRAPH INPUT =================

bool readGraph(RoadGraph &graph, map<string, int> &locationIndex)
{

    int n, m;

    cout << "\nNumber of locations: ";
    cin >> n;

    cout << "Number of roads/links: ";
    cin >> m;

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

// ================= DIJKSTRA =================

void runDijkstra()
{

    RoadGraph graph;
    map<string, int> locationIndex;

    if (!readGraph(graph, locationIndex))
        return;

    string sourceName, destinationName;

    cout << "Enter source: ";
    cin >> sourceName;

    cout << "Enter destination: ";
    cin >> destinationName;

    if (!locationIndex.count(sourceName) ||
        !locationIndex.count(destinationName))
    {

        cout << "Invalid location name.\n";
        return;
    }

    int source = locationIndex[sourceName];
    int destination = locationIndex[destinationName];

    Dijkstra dijkstra;

    DijkstraResult result =
        dijkstra.run(graph, source, destination);

    cout << "\nShortest distances from " << sourceName << ":\n";

    for (int i = 0; i < graph.locationNames.size(); i++)
    {

        cout << graph.locationNames[i] << ": ";

        if (result.distances[i] == INF)
            cout << "INF";
        else
            cout << result.distances[i];

        cout << "\n";
    }

    if (result.pathExists)
    {

        cout << "\nShortest path: ";

        for (int i = 0; i < result.path.size(); i++)
        {

            cout << graph.locationNames[result.path[i]];

            if (i != result.path.size() - 1)
                cout << " -> ";
        }

        cout << "\nTotal cost: "
             << result.distances[destination] << "\n";
    }
    else
    {
        cout << "\nNo path exists.\n";
    }
}

// ================= FLOYD-WARSHALL =================

void runFloydWarshall()
{

    RoadGraph graph;
    map<string, int> locationIndex;

    if (!readGraph(graph, locationIndex))
        return;

    FloydWarshall floydWarshall;

    vector<vector<int>> result =
        floydWarshall.run(graph);

    cout << "\nShortest Distance Matrix:\n\n";

    cout << "     ";

    for (int i = 0; i < graph.locationNames.size(); i++)
        cout << graph.locationNames[i] << "   ";

    cout << "\n";

    for (int i = 0; i < graph.locationNames.size(); i++)
    {

        cout << graph.locationNames[i] << "   ";

        for (int j = 0; j < graph.locationNames.size(); j++)
        {

            if (result[i][j] == INF)
                cout << "INF";
            else
                cout << result[i][j];

            cout << "   ";
        }

        cout << "\n";
    }
}

// ================= MINIMUM SPANNING TREE =================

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

        cout << "\nNo spanning tree exists. The graph is disconnected.\n";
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

// ================= TASK SCHEDULING =================

void runTaskScheduler()
{

    int n, m;

    cout << "\nNumber of tasks: ";
    cin >> n;

    cout << "Number of dependencies: ";
    cin >> m;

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

        int u = taskIndex[from];
        int v = taskIndex[to];

        dependencies.push_back(make_pair(u, v));
    }

    TaskScheduler scheduler;

    TaskScheduleResult result =
        scheduler.run(tasks, dependencies);

    if (result.cycleDetected)
    {

        cout << "\nCycle detected!\n";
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

// ================= KNAPSACK =================

void runKnapsack()
{

    int n, capacity;

    cout << "\nNumber of orders: ";
    cin >> n;

    cout << "Truck capacity: ";
    cin >> capacity;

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
            runDijkstra();
            break;

        case 2:
            runFloydWarshall();
            break;

        case 3:
            runMinimumSpanningTree();
            break;

        case 4:
            runTaskScheduler();
            break;

        case 5:
            runKnapsack();
            break;

        case 0:
            cout << "Exiting the system...\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
