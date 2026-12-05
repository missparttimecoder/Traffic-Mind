#pragma once
#ifndef CIRCULARQUEUE_H
#define CIRCULARQUEUE_H

#include <iostream>
#include <string>
using namespace std;

class CircularQueue
{
    friend struct WebBridge; 
private:
    static const int SIZE = 10;

    struct Vehicle
    {
        string name;
        int from;
        int to;
    };

    Vehicle queue[SIZE];
    int front, rear, count;

public:
    CircularQueue();

    bool enqueue(string name, int from, int to);
    bool dequeue(int& from, int& to);
    void display();
};

#endif