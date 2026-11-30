#include "EdgePriorityQueue.h"
#include "../Lab 11/Graph.h"
/*

Function find_set(set_array, x):
    If set_array[x] < 0:
        Return x
    Else:
        // Path compression: point x directly to the root on the way back
        set_array[x] = find_set(set_array, set_array[x])
        Return set_array[x]
*/
int Graph::find_set(int* set_array, int u) {
    return (set_array[u] < 0) ?  u:  (set_array[u]=find_set(set_array, set_array[u]));
    
}
/*
Procedure union_sets(set_array, root_u, root_v):
    // Both set_array[root_u] and set_array[root_v] are negative (storing -size)
    If set_array[root_u] <= set_array[root_v]:
        // root_u's tree is larger or equal; absorb root_v into root_u
        set_array[root_u] = set_array[root_u] + set_array[root)_v]
        set_array[root_v] = root_u
    Else:
        // root_v's tree is larger; absorb root_u into root_v
        set_array[root_v] = set_array[root_v] + set_array[root_u]
        set_array[root_u] = root_v
*/
void Graph::union_set(int * set_array, int u, int v) {
    if (u < 0 || u >= num_vertices || v < 0 || v >= num_vertices || u == v) {return;}
    if (set_array[u] <= set_array[v]) {
        set_array[u] = set_array[u] + set_array[v];
        set_array[v] = u;
    }
    else {
        set_array[v] = set_array[v] + set_array[u];
        set_array[u] = v;
    }
}
/*
// Inside Graph::Kruskal():
Allocate set_array of size V, every slot initialized to -1
Allocate mst_edges of size V - 1
Declare mst_count = 0

While epq.is_empty() == false AND mst_count < V - 1:
    Declare edge = epq.dequeue()
    Declare root_u = find_set(set_array, edge->u)
    Declare root_v = find_set(set_array, edge->v)

    If root_u != root_v:
        mst_edges[mst_count] = *edge
        mst_count = mst_count + 1
        union_sets(set_array, root_u, root_v)

    Delete edge

 */
void Graph::Kruskal() {
    int * disjoint_set = new int[num_vertices];
    for (int i = 0; i < num_vertices; i++) {
        disjoint_set[i] = -1;
    }
    EdgeNode* mst = new EdgeNode[num_vertices - 1]{};

    EdgePriorityQueue* ePQ = new EdgePriorityQueue(num_vertices - 1);
    for (int u = 0; u < (num_vertices); u++) {
        List* current_u_list = Pointing[u];
        Node* current_v_node = current_u_list->get_head();
        while (current_v_node) {
            int v = current_v_node->get_vertex_id();
            if (u < v){
                int w = current_v_node->get_weight();
                EdgeNode * edge = new EdgeNode(u, v, w);
                ePQ->enqueue(edge);
            }
        }
    }
    int mst_count = 0;
    
    delete[] mst;
    delete ePQ;
}