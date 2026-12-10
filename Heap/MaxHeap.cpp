#include "MaxHeap.h"
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

MaxHeap::MaxHeap()
{
    swapCount = 0;
}

int MaxHeap::parent(int i)
{
    return (i - 1) / 2;
}

int MaxHeap::leftChild(int i)
{
    return 2 * i + 1;
}

int MaxHeap::rightChild(int i)
{
    return 2 * i + 2;
}

bool MaxHeap::isMaxHeap(const vector<int>& a)
{
    for (int i = 1; i < (int)a.size(); i++)
        if (a[i] > a[parent(i)])
            return false;
    return true;
}

void MaxHeap::insert(int value)
{
    heap.push_back(value);
    bubbleUp(size() - 1);
}

void MaxHeap::bubbleUp(int index)
{
    while (index > 0 && heap[index] > heap[parent(index)]) {
        swapNodes(index, parent(index));
        index = parent(index);
    }
}

bool MaxHeap::removeMax(int& value)
{
    if (heap.empty())
        return false;
    value = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    if (!heap.empty())
        bubbleDown(0);
    return true;
}

void MaxHeap::bubbleDown(int index)
{
    int n = size();
    while (true) {
        int left = leftChild(index);
        int right = rightChild(index);
        int largest = index;
        if (left < n && heap[left] > heap[largest])
            largest = left;
        if (right < n && heap[right] > heap[largest])
            largest = right;
        if (largest == index)
            break;
        swapNodes(index, largest);
        index = largest;
    }
}

bool MaxHeap::getMax(int& value) const
{
    if (heap.empty())
        return false;
    value = heap[0];
    return true;
}

void MaxHeap::swapNodes(int a, int b)
{
    int temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
    swapCount++;
}

int MaxHeap::size() const
{
    return (int)heap.size();
}

bool MaxHeap::isEmpty() const { return heap.empty(); }
void MaxHeap::clear()         { heap.clear(); }
bool MaxHeap::isValid() const { return isMaxHeap(heap); }
int  MaxHeap::swaps() const   { return swapCount; }
void MaxHeap::resetSwaps()    { swapCount = 0; }

void MaxHeap::printArray() const
{
    if (heap.empty())
        cout << "(empty)";
    for (int value : heap)
        cout << value << " ";
}

void MaxHeap::printTree() const
{
    int n = size();
    int levels = 0;
    while ((1 << levels) - 1 < n)
        levels++;
    int index = 0;
    for (int level = 0; level < levels; level++) {
        int count = 1 << level;
        int slot = 4 << (levels - 1 - level);
        for (int k = 0; k < count && index < n; k++) {
            cout << setw(slot / 2 + 1) << heap[index]
                 << string(slot / 2 - 1, ' ');
            index++;
        }
        cout << endl;
    }
}
