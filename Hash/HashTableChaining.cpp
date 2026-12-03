#include "HashTableChaining.h"
#include "HashFunctions.h"
#include <iostream>
#include <iomanip>

using namespace std;

HashTableChaining::HashTableChaining(int tableSize)
    : table(tableSize), count(0)
{
}

bool HashTableChaining::insert(int key)
{
    if (key < 0 || search(key))
        return false;
    table[hashFunction(key, size())].push_back(key);
    count++;
    return true;
}

bool HashTableChaining::search(int key) const
{
    if (key < 0 || size() == 0)
        return false;
    const list<int>& chain = table[hashFunction(key, size())];
    for (int value : chain)
        if (value == key)
            return true;
    return false;
}

int HashTableChaining::longestChain() const
{
    int longest = 0;
    for (const list<int>& chain : table)
        if ((int)chain.size() > longest)
            longest = (int)chain.size();
    return longest;
}

bool HashTableChaining::remove(int key)
{
    if (!search(key))
        return false;
    table[hashFunction(key, size())].remove(key);
    count--;
    return true;
}

int HashTableChaining::size() const { return (int)table.size(); }
int HashTableChaining::keyCount() const { return count; }
double HashTableChaining::loadFactor() const { return size() == 0 ? 0.0 : (double)count / size(); }

void HashTableChaining::printTable() const
{
    for (int i = 0; i < size(); i++) {
        cout << setw(4) << i << ":";
        bool first = true;
        for (int key : table[i]) {
            cout << (first ? " " : " -> ") << key;
            first = false;
        }
        cout << endl;
    }
}
