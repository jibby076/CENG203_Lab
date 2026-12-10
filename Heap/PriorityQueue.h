#pragma once
#include "MaxHeap.h"

class PriorityQueue
{
private:
    MaxHeap heap;
    int nextTicket;

public:
    PriorityQueue();

    int enqueue(int priority);
    bool dequeue(int& priority, int& ticket);
    bool isEmpty() const;
    int size() const;
};
