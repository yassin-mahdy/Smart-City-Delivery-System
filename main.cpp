#include <iostream>
#include "Dijkstra.h"
#include "FloydWarshall.h"
#include "MinimumSpanningTree.h"
#include "TaskScheduler.h"
#include "Knapsack.h"

using namespace std;

void displayMenu() {
    cout << "\n===== Smart City Delivery System =====\n";
    cout << "1. Dijkstra - Single-source shortest path\n";
    cout << "2. Floyd-Warshall - All-pairs shortest paths\n";
    cout << "3. Minimum Spanning Tree - Kruskal\n";
    cout << "4. Task Scheduling - Kahn's algorithm\n";
    cout << "5. Vehicle Loading - 0/1 Knapsack\n";
    cout << "0. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    int choice;

    do {
        displayMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Dijkstra module: integration TODO.\n";
                break;
            case 2:
                cout << "Floyd-Warshall module: integration TODO.\n";
                break;
            case 3:
                cout << "Minimum Spanning Tree module: integration TODO.\n";
                break;
            case 4:
                cout << "Task Scheduling module: integration TODO.\n";
                break;
            case 5:
                cout << "Knapsack module: integration TODO.\n";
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
