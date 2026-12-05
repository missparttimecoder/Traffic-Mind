#include <iostream>
#include <string>
#include <limits>
#include "Graph.h"
#include "CircularQueue.h"
#include "MaxHeap.h"
#include "WebServer.h"
using namespace std;

int getNumber(string message)
{
    int value;

    while (true)
    {
        cout << message;

        if (cin >> value)
            return value;

        if (cin.eof())
            return -1;

        cout << "Invalid input! Enter a number.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int getLocation(string message)
{
    char location;

    while (true)
    {
        cout << message;

        if (!(cin >> location))
            return -1;

        if (location >= 'a' && location <= 'f')
            location = char(location - 'a' + 'A');

        if (location >= 'A' && location <= 'F')
            return location - 'A';

        cout << "Invalid location! Choose A-F.\n";
    }
}

int main()
{
    Graph city;
    CircularQueue normalTraffic;
    MaxHeap emergencyTraffic;

    int choice;

    do
    {
        cout << "\n========== TRAFFICMIND ==========\n";
        cout << "1. Display City Locations\n";
        cout << "2. Display Connected Roads\n";
        cout << "3. Display Adjacency Matrix\n";
        cout << "4. Find Route using BFS\n";
        cout << "5. Explore Routes using DFS\n";
        cout << "6. Find Shortest Route using Dijkstra\n";
        cout << "7. Add Normal Vehicle\n";
        cout << "8. Process Normal Vehicle\n";
        cout << "9. Add Emergency Vehicle\n";
        cout << "10. Process Emergency Vehicle\n";
        cout << "11. Display Traffic Queues\n";
        cout << "12. Manually Update Congestion\n";
        cout << "13. Display Road Congestion\n";
        cout << "14. Exit\n";
        cout << "15. Open Web Interface\n";

        choice = getNumber("\nEnter choice: ");

        if (choice == -1)
            break;

        if (choice == 1)
            city.displayLocations();

        else if (choice == 2)
            city.displayRoads();

        else if (choice == 3)
            city.displayMatrix();

        else if (choice >= 4 && choice <= 6)
        {
            city.displayLocations();

            int from = getLocation("Enter starting location (A-F): ");

            if (from == -1)
                break;

            if (choice == 5)
                city.exploreDFS(from);

            else
            {
                int to = getLocation("Enter destination (A-F): ");

                if (to == -1)
                    break;

                if (choice == 4)
                    city.findRouteBFS(from, to);
                else
                    city.shortestRoute(from, to);
            }
        }

        else if (choice == 7 || choice == 9)
        {
            string name;

            cout << "Enter vehicle name: ";
            cin >> name;

            city.displayLocations();

            int from = getLocation("Enter starting location (A-F): ");

            if (from == -1)
                break;

            int to = getLocation("Enter destination (A-F): ");

            if (to == -1)
                break;

            if (from == to)
            {
                cout << "Starting location and destination cannot be the same!\n";
                continue;
            }

            if (choice == 7)
            {
                if (normalTraffic.enqueue(name, from, to))
                    city.addVehiclesToRoad(from, to, 1);
            }
            else
            {
                cout << "\nEmergency priorities:\n";
                cout << "Ambulance = 10\n";
                cout << "FireTruck = 9\n";
                cout << "Police = 8\n";

                int priority = getNumber("Enter priority: ");

                if (priority == -1)
                    break;

                if (priority < 1 || priority > 10)
                {
                    cout << "Invalid priority! Choose 1-10.\n";
                    continue;
                }

                if (emergencyTraffic.insert(name, priority, from, to))
                    city.addVehiclesToRoad(from, to, 1);
            }
        }

        else if (choice == 8)
        {
            int from, to;

            if (normalTraffic.dequeue(from, to))
                city.removeVehicleFromRoad(from, to);
        }

        else if (choice == 10)
        {
            int from, to;

            if (emergencyTraffic.removeMax(from, to))
                city.removeVehicleFromRoad(from, to);
        }

        else if (choice == 11)
        {
            normalTraffic.display();
            emergencyTraffic.display();
        }

        else if (choice == 12)
        {
            city.displayLocations();

            int from = getLocation("Enter starting location (A-F): ");

            if (from == -1)
                break;

            int to = getLocation("Enter destination (A-F): ");

            if (to == -1)
                break;

            if (from == to)
            {
                cout << "Choose two different locations!\n";
                continue;
            }

            cout << "\nCONGESTION LEVELS\n";
            cout << "1. Low\n";
            cout << "2. Medium\n";
            cout << "3. High\n";

            int level = getNumber("Enter congestion level: ");

            if (level == -1)
                break;

            city.updateCongestion(from, to, level);
        }

        else if (choice == 13)
            city.displayCongestion();

        else if (choice == 14)
            cout << "Exiting TrafficMind...\n";

        else if (choice == 15)
            runWebServer();

        else
            cout << "Invalid choice! Choose 1-15.\n";

    } while (choice != 14);

    return 0;
}
