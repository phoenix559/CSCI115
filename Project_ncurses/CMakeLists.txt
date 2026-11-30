add_executable(nCurses_Project
        main.cpp
        Map.cpp
        Map.h
        Animal.cpp
        Animal.h
        AnimalCrossing.cpp
        AnimalCrossing.h
        NcursesIO.cpp
        NcursesIO.h
        "../Lab 11/Graph.cpp"
        "../Lab 11/Graph.h"
        "../Lab 11/List.cpp"
        "../Lab 11/List.h"
        "../Lab 11/PriorityQueue.cpp"
        "../Lab 11/PriorityQueue.h"
)

target_include_directories(nCurses_Project PRIVATE "../Lab 11")
target_link_libraries(nCurses_Project PRIVATE ncurses)
configure_file(map1.txt map1.txt COPYONLY)
configure_file(map2.txt map2.txt COPYONLY)
configure_file(map3.txt map3.txt COPYONLY)
