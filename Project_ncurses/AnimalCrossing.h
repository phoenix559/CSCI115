//
// Created by phoenix559 on 11/15/26.
//

#ifndef CSCI115_ANIMALCROSSING_H
#define CSCI115_ANIMALCROSSING_H
#include "Map.h"
#include "Animal.h"
#include "../Lab 11/Graph.h"
#ifdef _WIN32
         #include <curses.h>
     #else
         #include <ncurses.h>
#endif
#include "NcursesIO.h"

class AnimalCrossing {
private:
    Map* map = nullptr;
    Graph* g = nullptr;
    Animal** animals = nullptr;
    int animal_count = 4;
    bool* has_moved = nullptr;
    std::string map_filename = "";
    WINDOW* load_window = nullptr;
    WINDOW* map_outer = nullptr;
    WINDOW* map_inner = nullptr;
    WINDOW* map_info = nullptr;

    void reset_info_window();
    void generate_load_window();
    void generate_game_windows();
    void set_filename();   
    void generate_map();
    void generate_graph();
    int random_number(int min = 0, int max = 19) const;
    bool is_valid_spawn(Animal* current_animal, std::pair<int, int> current_position_animal, const std::pair<int, 
        int>* positions, int placed_count) const; 
    bool parse_coordinates(const std::string& input, int& r, int& c) const;
    void spawn_animals();
    void apply_animal_weights(int current_animal_index);
    std::pair<int*,int> reconstruct_path(const std::pair<bool, int*> path, int target);
    void move_animal(int current_animal_index, std::pair<int*, int> reconstructed_path);
public:
    AnimalCrossing();
    ~AnimalCrossing();
    void clean_up();
    void reset();
    std::string get_filename();
    void navigate_to_target(int current_animal_index, int v);
    void display_map();
    std::pair<int, int> select_target_location();
    void game_loop();
    
};


#endif //CSCI115_ANIMALCROSSING_H
