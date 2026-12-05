#pragma once
#include "MaxHeap.h"

MaxHeap::MaxHeap()
{
    heapSize = 0;
}

bool MaxHeap::insert(string name, int priority, int from, int to)
{
    if (heapSize == SIZE)
    {
        cout << "Emergency heap is full!\n";
        return false;
    }

    int i = heapSize;

    heap[i].name = name;
    heap[i].priority = priority;
    heap[i].from = from;
    heap[i].to = to;

    heapSize++;

    while (i > 0 &&
        heap[(i - 1) / 2].priority < heap[i].priority)
    {
        EmergencyVehicle temp = heap[i];
        heap[i] = heap[(i - 1) / 2];
        heap[(i - 1) / 2] = temp;

        i = (i - 1) / 2;
    }

    cout << name << " added to emergency heap.\n";
    return true;
}

bool MaxHeap::removeMax(int& from, int& to)
{
    if (heapSize == 0)
    {
        cout << "Emergency heap is empty!\n";
        return false;
    }

    cout << "Processing emergency vehicle: "
        << heap[0].name
        << " (Priority " << heap[0].priority << ")\n";

    from = heap[0].from;
    to = heap[0].to;

    heap[0] = heap[heapSize - 1];
    heapSize--;

    int i = 0;

    while (true)
    {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < heapSize &&
            heap[left].priority > heap[largest].priority)
        {
            largest = left;
        }

        if (right < heapSize &&
            heap[right].priority > heap[largest].priority)
        {
            largest = right;
        }

        if (largest == i)
            break;

        EmergencyVehicle temp = heap[i];
        heap[i] = heap[largest];
        heap[largest] = temp;

        i = largest;
    }

    return true;
}

void MaxHeap::display()
{
    cout << "\nEMERGENCY VEHICLE HEAP:\n";

    if (heapSize == 0)
    {
        cout << "Empty\n";
        return;
    }

    for (int i = 0; i < heapSize; i++)
    {
        cout << heap[i].name
            << " | Priority: " << heap[i].priority
            << " | " << char('A' + heap[i].from)
            << " to " << char('A' + heap[i].to)
            << endl;
    }
}
