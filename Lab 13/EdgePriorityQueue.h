//
// Created by phoenix559 on 11/28/26.
//

#ifndef CSCI115_EDGEPRIORITYQUEUE_H
#define CSCI115_EDGEPRIORITYQUEUE_H

#include <climits>
#include <utility>
#define MAX_CAPACITY 512

    struct EdgeNode {
        int u = -1;
        int v = -1;
        int w = INT_MAX;
        EdgeNode(int u = -1, int v = -1, int w = INT_MAX);
    };


class EdgePriorityQueue {
private:
    EdgeNode ** data = nullptr;
    int size = 0;
    int capacity = MAX_CAPACITY;
    void sift_up(int index);
    void sift_down(int index);
public:
    EdgePriorityQueue();
    EdgePriorityQueue(int max_capacity, EdgeNode *arg_data = nullptr);
    ~EdgePriorityQueue();
    void enqueue(EdgeNode * edge);
    EdgeNode * dequeue();
    bool is_empty();
    int get_size();
};

#endif //CSCI115_EDGEPRIORITYQUEUE_H
