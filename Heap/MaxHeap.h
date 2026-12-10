#pragma once
#include <vector>

class MaxHeap
{
private:
    std::vector<int> heap;
    int swapCount;

    void swapNodes(int a, int b);
    void bubbleUp(int index);
    void bubbleDown(int index);

public:
    MaxHeap();

    static int parent(int i);
    static int leftChild(int i);
    static int rightChild(int i);
    static bool isMaxHeap(const std::vector<int>& a);

    void insert(int value);
    bool removeMax(int& value);
    bool getMax(int& value) const;

    int size() const;
    bool isEmpty() const;
    void clear();
    bool isValid() const;
    int swaps() const;
    void resetSwaps();
    void printArray() const;
    void printTree() const;
};
