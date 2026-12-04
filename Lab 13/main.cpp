#include <iostream>
#include <ostream>

#include "../Lab 11/Graph.h"


int main () {
    Graph g = Graph(8);
    g.Add(1,2,5);
    g.Add(1,4,17);
    g.Add(2,3,13);
    g.Add(2,4,12);
    g.Add(2,7,8);
    g.Add(3,5,6);
    g.Add(3,7,11);
    g.Add(4,6,10);
    g.Add(4,7,8);
    g.Add(5,7,14);
    g.Add(6,7,4);
    g.Kruskal();
    return 0;
}