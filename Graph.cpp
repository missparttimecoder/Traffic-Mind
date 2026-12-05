
#include "Graph.h"
#include <climits>

Graph::Graph()
{
    locations[0] = "University";
    locations[1] = "Main Chowk";
    locations[2] = "City Center";
    locations[3] = "Shopping Mall";
    locations[4] = "General Hospital";
    locations[5] = "Airport";

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            matrix[i][j] = (i == j) ? 0 : -1;
            baseMatrix[i][j] = (i == j) ? 0 : -1;
            trafficCount[i][j] = 0;
        }
    }

    addRoad(0, 1, 4);
    addRoad(0, 2, 2);
    addRoad(1, 2, 1);
    addRoad(1, 3, 5);
    addRoad(2, 3, 8);
    addRoad(2, 4, 10);
    addRoad(3, 4, 2);
    addRoad(3, 5, 6);
    addRoad(4, 5, 3);
}

void Graph::addRoad(int from, int to, int time)
{
    matrix[from][to] = time;
    matrix[to][from] = time;

    baseMatrix[from][to] = time;
    baseMatrix[to][from] = time;
}

void Graph::refreshRoad(int from, int to)
{
    int count = trafficCount[from][to];
    int baseTime = baseMatrix[from][to];

    if (count <= 3)
        matrix[from][to] = baseTime;
    else if (count <= 7)
        matrix[from][to] = (baseTime * 3 + 1) / 2;
    else
        matrix[from][to] = baseTime * 2;

    matrix[to][from] = matrix[from][to];
}

void Graph::displayLocations()
{
    cout << "\nCITY LOCATIONS\n";

    for (int i = 0; i < SIZE; i++)
        cout << char('A' + i) << " - " << locations[i] << endl;
}

void Graph::displayRoads()
{
    cout << "\nCONNECTED ROADS\n";

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = i + 1; j < SIZE; j++)
        {
            if (matrix[i][j] != -1)
            {
                cout << char('A' + i) << " - "
                    << char('A' + j) << " : "
                    << matrix[i][j] << " minutes\n";
            }
        }
    }
}

void Graph::displayMatrix()
{
    cout << "\nADJACENCY MATRIX\n\n";
    cout << "   A  B  C  D  E  F\n";

    for (int i = 0; i < SIZE; i++)
    {
        cout << char('A' + i) << "  ";

        for (int j = 0; j < SIZE; j++)
            cout << matrix[i][j] << "  ";

        cout << endl;
    }
}

void Graph::findRouteBFS(int start, int destination)
{
    int queue[SIZE];
    int front = 0, rear = 0;
    int parent[SIZE];
    bool visited[SIZE] = {};

    for (int i = 0; i < SIZE; i++)
        parent[i] = -1;

    queue[rear++] = start;
    visited[start] = true;

    while (front < rear)
    {
        int current = queue[front++];

        if (current == destination)
            break;

        for (int i = 0; i < SIZE; i++)
        {
            if (matrix[current][i] != -1 &&
                i != current && !visited[i])
            {
                visited[i] = true;
                parent[i] = current;
                queue[rear++] = i;
            }
        }
    }

    if (!visited[destination])
    {
        cout << "No route found!\n";
        return;
    }

    int path[SIZE], count = 0;
    int current = destination;

    while (current != -1)
    {
        path[count++] = current;
        current = parent[current];
    }

    cout << "\nBFS ROUTE: ";

    for (int i = count - 1; i >= 0; i--)
    {
        cout << char('A' + path[i]);

        if (i > 0)
            cout << " -> ";
    }

    cout << endl;
}

void Graph::dfsVisit(int current, bool visited[])
{
    visited[current] = true;

    cout << char('A' + current) << " - "
        << locations[current] << endl;

    for (int i = 0; i < SIZE; i++)
    {
        if (matrix[current][i] != -1 &&
            i != current && !visited[i])
        {
            dfsVisit(i, visited);
        }
    }
}

void Graph::exploreDFS(int start)
{
    bool visited[SIZE] = {};

    cout << "\nDFS EXPLORATION:\n";
    dfsVisit(start, visited);
}

void Graph::shortestRoute(int start, int destination)
{
    int distance[SIZE];
    int parent[SIZE];
    bool visited[SIZE] = {};

    for (int i = 0; i < SIZE; i++)
    {
        distance[i] = INT_MAX;
        parent[i] = -1;
    }

    distance[start] = 0;

    for (int count = 0; count < SIZE; count++)
    {
        int u = -1;
        int minimum = INT_MAX;

        for (int i = 0; i < SIZE; i++)
        {
            if (!visited[i] && distance[i] < minimum)
            {
                minimum = distance[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        visited[u] = true;

        for (int v = 0; v < SIZE; v++)
        {
            if (matrix[u][v] > 0 &&
                !visited[v] &&
                distance[u] != INT_MAX &&
                distance[u] + matrix[u][v] < distance[v])
            {
                distance[v] = distance[u] + matrix[u][v];
                parent[v] = u;
            }
        }
    }

    if (distance[destination] == INT_MAX)
    {
        cout << "No route found!\n";
        return;
    }

    int path[SIZE], count = 0;
    int current = destination;

    while (current != -1)
    {
        path[count++] = current;
        current = parent[current];
    }

    cout << "\nRECOMMENDED SHORTEST ROUTE: ";

    for (int i = count - 1; i >= 0; i--)
    {
        cout << char('A' + path[i]);

        if (i > 0)
            cout << " -> ";
    }

    cout << "\nEstimated travel time: "
        << distance[destination] << " minutes\n";
}

void Graph::addVehiclesToRoad(int from, int to, int vehicles)
{
    if (baseMatrix[from][to] == -1)
    {
        cout << "No road exists between these locations!\n";
        return;
    }

    if (vehicles <= 0)
    {
        cout << "Vehicle count must be positive!\n";
        return;
    }

    trafficCount[from][to] += vehicles;
    trafficCount[to][from] = trafficCount[from][to];

    refreshRoad(from, to);

    cout << "\nTraffic updated successfully!\n";
    displayCongestion();
}

void Graph::removeVehicleFromRoad(int from, int to)
{
    if (trafficCount[from][to] > 0)
    {
        trafficCount[from][to]--;
        trafficCount[to][from] = trafficCount[from][to];

        refreshRoad(from, to);
    }
}

void Graph::displayCongestion()
{
    cout << "\nROAD CONGESTION STATUS\n";

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = i + 1; j < SIZE; j++)
        {
            if (baseMatrix[i][j] != -1)
            {
                cout << char('A' + i) << " - "
                    << char('A' + j)
                    << " | Vehicles: " << trafficCount[i][j]
                    << " | Travel time: " << matrix[i][j]
                    << " minutes | ";

                if (trafficCount[i][j] <= 3)
                    cout << "Low";
                else if (trafficCount[i][j] <= 7)
                    cout << "Medium";
                else
                    cout << "High";

                cout << " congestion\n";
            }
        }
    }
}

void Graph::updateCongestion(int from, int to, int level)
{
    if (baseMatrix[from][to] == -1)
    {
        cout << "No road exists between these locations!\n";
        return;
    }

    if (level == 1)
    {
        trafficCount[from][to] = 0;
        trafficCount[to][from] = 0;
    }
    else if (level == 2)
    {
        trafficCount[from][to] = 5;
        trafficCount[to][from] = 5;
    }
    else if (level == 3)
    {
        trafficCount[from][to] = 8;
        trafficCount[to][from] = 8;
    }
    else
    {
        cout << "Invalid congestion level!\n";
        return;
    }

    refreshRoad(from, to);

    cout << "\nCongestion updated successfully!\n";
    cout << "New travel time: "
        << matrix[from][to] << " minutes\n";
}
