#include "HashFunctions.h"
#include <iostream>
#include <iomanip>

using namespace std;

int hashFunction(int key, int tableSize)
{
    return key % tableSize;
}

vector<int> bucketCounts(const vector<int>& keys, int tableSize)
{
    vector<int> counts(tableSize, 0);
    for (int key : keys)
        counts[hashFunction(key, tableSize)]++;
    return counts;
}

void printBuckets(const vector<int>& counts)
{
    int used = 0;
    int most = 0;
    cout << " slot :";
    for (int i = 0; i < (int)counts.size(); i++)
        cout << setw(3) << i;
    cout << endl << " count:";
    for (int c : counts) {
        cout << setw(3) << c;
        if (c > 0) used++;
        if (c > most) most = c;
    }
    cout << " used " << used << " of " << counts.size()
         << ", max " << most << endl;
}
