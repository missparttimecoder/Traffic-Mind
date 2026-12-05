#include "CircularQueue.h"

CircularQueue::CircularQueue()
{
    front = 0;
    rear = -1;
    count = 0;
}

bool CircularQueue::enqueue(string name, int from, int to)
{
    if (count == SIZE)
    {
        cout << "Normal queue is full!\n";
        return false;
    }

    rear = (rear + 1) % SIZE;

    queue[rear].name = name;
    queue[rear].from = from;
    queue[rear].to = to;

    count++;

    cout << name << " added to normal traffic queue.\n";
    return true;
}

bool CircularQueue::dequeue(int& from, int& to)
{
    if (count == 0)
    {
        cout << "Normal queue is empty!\n";
        return false;
    }

    cout << "Processing vehicle: "
        << queue[front].name << endl;

    from = queue[front].from;
    to = queue[front].to;

    front = (front + 1) % SIZE;
    count--;

    return true;
}

void CircularQueue::display()
{
    cout << "\nNORMAL VEHICLE QUEUE:\n";

    if (count == 0)
    {
        cout << "Empty\n";
        return;
    }

    for (int i = 0; i < count; i++)
    {
        int index = (front + i) % SIZE;

        cout << queue[index].name
            << " | " << char('A' + queue[index].from)
            << " to " << char('A' + queue[index].to)
            << endl;
    }
}