#include "Labs.h"
#include "../Hash/HashFunctions.h"
#include "../Hash/HashTableChaining.h"
#include "../Hash/HashTableOpen.h"
#include <iostream>
#include <iomanip>
#include <vector>

using namespace std;

static void insertAll(const char* label, HashTableOpen& table, const vector<int>& keys)
{
    int total = 0;
    int maximum = 0;
    cout << label << " probes";
    for (int key : keys) {
        int probes = 0;
        bool inserted = table.insert(key, probes);
        cout << " " << key << ":" << probes;
        if (!inserted) cout << " FAILED";
        total += probes;
        if (probes > maximum) maximum = probes;
    }
    cout << endl << label << " total " << total << " max " << maximum
         << " load factor " << table.loadFactor() << endl;
    table.printTable();
}

static void printBucketsFor(const vector<int>& keys, int tableSize)
{
    cout << "[Q1] keys";
    for (int key : keys) cout << " " << key;
    cout << ", table size " << tableSize << ":" << endl;
    printBuckets(bucketCounts(keys, tableSize));
}

void runWeek08()
{
    cout << "--- Week 8: Hashing and Hash Tables ---" << endl;
    cout << boolalpha << fixed << setprecision(2);

    vector<int> keys = { 23, 43, 12, 56, 99, 21 };
    vector<int> fives = { 15, 25, 35, 45, 55, 65 };
    vector<int> elevens = { 11, 22, 33, 44, 55, 66, 77 };

    cout << "[Q1] hashFunction(23, 10) = " << hashFunction(23, 10)
         << " hashFunction(23, 11) = " << hashFunction(23, 11) << endl;
    printBucketsFor(keys, 10);
    printBucketsFor(keys, 11);
    printBucketsFor(fives, 10);
    printBucketsFor(fives, 11);

    HashTableChaining chain(11);
    for (int key : keys) chain.insert(key);
    cout << "[Q2] insert(21) again = " << chain.insert(21) << endl;
    chain.printTable();
    cout << "[Q2] search(56) = " << chain.search(56)
         << " search(34) = " << chain.search(34) << endl;
    cout << "[Q2] keys " << chain.keyCount() << " load factor "
         << chain.loadFactor() << " longest chain " << chain.longestChain() << endl;

    HashTableOpen linear(11, HashTableOpen::LINEAR);
    insertAll("[Q3]", linear, keys);
    int probes = 0;
    cout << "[Q3] search(56) = " << linear.search(56, probes)
         << " (" << probes << " probes)";
    cout << " search(34) = " << linear.search(34, probes)
         << " (" << probes << " probes)" << endl;

    HashTableOpen quad(11, HashTableOpen::QUADRATIC);
    insertAll("[Q4]", quad, keys);
    HashTableOpen dbl(11, HashTableOpen::DOUBLE_HASH);
    cout << "[Q5] hash2(12) = " << dbl.hash2(12)
         << " hash2(56) = " << dbl.hash2(56)
         << " hash2(21) = " << dbl.hash2(21) << endl;
    insertAll("[Q5]", dbl, keys);

    cout << "[Q7] remove(12) = " << linear.remove(12)
         << " remove(12) again = " << linear.remove(12) << endl;
    linear.printTable();
    cout << "[Q7] search(56) = " << linear.search(56, probes)
         << " (" << probes << " probes)" << endl;
    cout << "[Q7] chaining: remove(12) = " << chain.remove(12)
         << " search(56) = " << chain.search(56)
         << " keys " << chain.keyCount() << endl;
}