#include "PriorityQueue.h"

const int MAX_TICKETS = 1000;

PriorityQueue::PriorityQueue()
{
    nextTicket = 0;
}

int PriorityQueue::enqueue(int priority)
{
    int ticket = nextTicket++;
    int key = priority * MAX_TICKETS + (MAX_TICKETS - 1 - ticket);
    heap.insert(key);
    return ticket;
}

bool PriorityQueue::dequeue(int& priority, int& ticket)
{
    int key = 0;
    if (!heap.removeMax(key))
        return false;
    priority = key / MAX_TICKETS;
    ticket = (MAX_TICKETS - 1) - (key % MAX_TICKETS);
    return true;
}

bool PriorityQueue::isEmpty() const { return heap.isEmpty(); }
int  PriorityQueue::size() const    { return heap.size(); }
