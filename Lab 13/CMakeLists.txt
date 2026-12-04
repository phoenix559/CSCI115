add_executable(Kruskal
        main.cpp
        EdgePriorityQueue.cpp
        EdgePriorityQueue.h
        "../Lab 11/Graph.cpp"
        "../Lab 11/Graph.h"
        "../Lab 11/List.cpp"
        "../Lab 11/List.h"
        "../Lab 11/PriorityQueue.cpp"
        "../Lab 11/PriorityQueue.h"
)

target_include_directories(Kruskal PRIVATE "../Lab 11")