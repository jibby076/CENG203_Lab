#pragma once

#include <vector>
#include <list>

class HashTableChaining
{
private:
    std::vector<std::list<int>> table;
    int count;

public:
    HashTableChaining(int tableSize);
    bool insert(int key);
    bool search(int key) const;
    int longestChain() const;
    bool remove(int key);
    int size() const;
    int keyCount() const;
    double loadFactor() const;
    void printTable() const;
};
