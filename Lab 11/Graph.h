#ifndef CSCI115_GRAPH_H
#define CSCI115_GRAPH_H

#include <utility>
#include "List.h"
#include "../Lab 13/EdgePriorityQueue.h"

class Graph
{
private:
    int num_vertices;
    List** Pointing; // Dynamic array of List pointers (adjacency list)3
    void print_dijkstra_results(int source_vertex, int* distance, int* predecessor);
    int find_set(int *set_array, int u);
    void union_set(int *set_array, int u, int v);
    EdgePriorityQueue *populate_edge_priority_queue();
    int *generate_set_array();
    void print_kruskal(EdgeNode* mst, int mst_count);

public:
    Graph(int num_vertices = 0);
    ~Graph();

    bool check_exist(int u, int v);
    void Add(int u, int v, int w = 1);
    void Remove(int u, int v);
    int retrieve_edge(int u, int v);
    List* adjacent_vertices(int u) const;
    void Print();
    //void BFS(int start_vertex);

    int get_num_vertices() const;
    
    int* Dijkstra(int source_vertex);
    std::pair<bool,int*> Dijkstra(int source_vertex, int destination_vertex);
    void Dijkstra(int source_vertex, int* destinations, int num_destinations);
 
    void Kruskal();


};

#endif //CSCI115_GRAPH_H
