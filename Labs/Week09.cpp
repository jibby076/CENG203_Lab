#include "Labs.h"
#include "../Graph/Graph.h"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

Graph w9Graph(int vertices, bool isDirected, const vector<int>& edges)
{
    Graph g(vertices, isDirected);
    for (int i = 0; i + 1 < (int)edges.size(); i += 2)
        g.addEdge(edges[i], edges[i + 1]);
    return g;
}

void w9Print(const vector<int>& vertices)
{
    for (int v : vertices)
        cout << " " << v;
}

void w9Cycles(const char* tag, const char* name, const Graph& g)
{
    bool directedTest = g.hasCycle();
    bool undirectedTest = g.hasCycleUndirected();
    cout << tag << " " << name << ": hasCycle = " << directedTest
        << "  hasCycleUndirected = " << undirectedTest << endl;
}

void runWeek09()
{
    cout << "--- Week 9: Graphs and Graph Representations ---" << endl;
    cout << boolalpha;

    Graph dir = w9Graph(3, true, { 0,1,  0,2,  1,2 });
    Graph und = w9Graph(3, false, { 0,1,  0,2,  1,2 });
    cout << "[Q1] directed, " << dir.edgeCount() << " edges:" << endl;
    dir.display();
    cout << "[Q1] undirected, " << und.edgeCount() << " edges:" << endl;
    und.display();
    bool a = und.addEdge(1, 5);
    bool b = und.addEdge(2, 2);
    bool c = und.addEdge(1, 0);
    cout << "[Q1] addEdge(1, 5) = " << a << "  addEdge(2, 2) = " << b
        << "  addEdge(1, 0) = " << c << endl;

    Graph d4 = w9Graph(4, true, { 0,1,  0,2,  1,3,  2,3,  3,0 });
    Graph u4 = w9Graph(4, false, { 0,1,  0,2,  1,3,  2,3 });
    cout << "[Q2] directed, " << d4.edgeCount() << " edges:" << endl;
    d4.display();
    d4.printDegrees();
    cout << "[Q2] undirected, " << u4.edgeCount() << " edges:" << endl;
    u4.display();
    u4.printDegrees();

    cout << "[Q3] matrix of the directed graph of Q2:" << endl;
    d4.printMatrix();
    cout << "[Q3] matrix of the undirected graph of Q2:" << endl;
    u4.printMatrix();
    bool e1 = d4.hasEdge(3, 0);
    bool e2 = d4.hasEdge(0, 3);
    bool e3 = u4.hasEdge(3, 1);
    cout << "[Q3] directed:   hasEdge(3, 0) = " << e1
        << "  hasEdge(0, 3) = " << e2 << endl;
    cout << "[Q3] undirected: hasEdge(3, 1) = " << e3 << endl;

    Graph ring = w9Graph(4, true, { 0,1,  1,2,  2,3,  3,0 });
    Graph dag = w9Graph(5, true, { 0,1,  0,2,  1,3,  2,4,  3,4 });
    bool r1 = ring.hasCycle();
    bool r2 = ring.isDAG();
    cout << "[Q4] ring 0->1->2->3->0: hasCycle = " << r1 << "  isDAG = "
        << r2 << endl;
    r1 = dag.hasCycle();
    r2 = dag.isDAG();
    cout << "[Q4] 5-vertex graph:      hasCycle = " << r1 << "  isDAG = "
        << r2 << endl;
    dag.display();
    r1 = d4.hasCycle();
    cout << "[Q4] directed graph of Q2: hasCycle = " << r1 << endl;

    Graph triangle = w9Graph(3, false, { 0,1,  1,2,  2,0 });
    Graph path = w9Graph(3, false, { 0,1,  1,2 });
    Graph twoParts = w9Graph(5, false, { 0,1,  2,3,  3,4,  4,2 });
    w9Cycles("[Q5]", "triangle 0-1-2-0 ", triangle);
    w9Cycles("[Q5]", "path 0-1-2       ", path);
    w9Cycles("[Q5]", "0-1 and 2-3-4-2  ", twoParts);

    const string courses[] = { "Math 101", "Programming I",
        "Data Structures", "Algorithms", "Database Systems",
        "AI Fundamentals" };
    Graph plan = w9Graph(6, true,
        { 0,1,  1,2,  2,3,  1,4,  3,5,  4,5 });
    vector<int> order;
    bool ok = plan.topologicalSort(order);
    cout << "[Q6] courses: sorted = " << ok << ", order:";
    w9Print(order);
    cout << endl;
    for (int i = 0; i < (int)order.size(); i++) {
        int v = order[i];
        string name = (v >= 0 && v < 6) ? courses[v] : "??";
        cout << "[Q6]   " << i + 1 << ". " << name << endl;
    }
    ok = dag.topologicalSort(order);
    cout << "[Q6] 5-vertex graph of Q4: sorted = " << ok << ", order:";
    w9Print(order);
    cout << endl;
    ok = und.topologicalSort(order);
    cout << "[Q6] undirected graph of Q1: sorted = " << ok << endl;

    ok = ring.topologicalSort(order);
    cout << "[Q7] ring of Q4: sorted = " << ok << ", order:";
    w9Print(order);
    cout << endl;
    Graph bad = w9Graph(6, true, { 0,1,  1,2,  2,3,  3,1,  3,4,  0,5 });
    ok = bad.topologicalSort(order);
    cout << "[Q7] 6 courses: sorted = " << ok << ", order:";
    w9Print(order);
    cout << endl;
    bool removed = bad.removeEdge(3, 1);
    bool again = bad.removeEdge(3, 1);
    cout << "[Q7] removeEdge(3, 1) = " << removed << "  again = " << again
        << endl;
    ok = bad.topologicalSort(order);
    cout << "[Q7] 6 courses: sorted = " << ok << ", order:";
    w9Print(order);
    cout << endl;
    removed = und.removeEdge(2, 0);
    cout << "[Q7] undirected graph of Q1: removeEdge(2, 0) = " << removed
        << ", " << und.edgeCount() << " edges left:" << endl;
    und.display();
}
