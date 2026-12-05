#pragma once
#ifndef MAXHEAP_H
#define MAXHEAP_H

#include <iostream>
#include <string>
using namespace std;

class MaxHeap
{
    friend struct WebBridge; 
private:
    static const int SIZE = 10;

    struct EmergencyVehicle
    {
        string name;
        int priority;
        int from;
        int to;
    };

    EmergencyVehicle heap[SIZE];
    int heapSize;

public:
    MaxHeap();

    bool insert(string name, int priority, int from, int to);
    bool removeMax(int& from, int& to);
    void display();
};

#endif