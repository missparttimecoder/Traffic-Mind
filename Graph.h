#pragma once

#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <string>
using namespace std;

class Graph
{
    friend struct WebBridge; 
private:
    static const int SIZE = 6;

    string locations[SIZE];
    int matrix[SIZE][SIZE];
    int baseMatrix[SIZE][SIZE];
    int trafficCount[SIZE][SIZE];

    void dfsVisit(int current, bool visited[]);
    void refreshRoad(int from, int to);

public:
    Graph();

    void addRoad(int from, int to, int time);
    void displayLocations();
    void displayRoads();
    void displayMatrix();

    void findRouteBFS(int start, int destination);
    void exploreDFS(int start);
    void shortestRoute(int start, int destination);

    void updateCongestion(int from, int to, int level);
    void addVehiclesToRoad(int from, int to, int vehicles);
    void removeVehicleFromRoad(int from, int to);
    void displayCongestion();
};

#endif