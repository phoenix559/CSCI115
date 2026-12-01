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
    //Properties
    int animal_count = 4;
    std::string map_filename = "";
    
    // Owned Pointers
    Map* map = nullptr;
    Graph* g = nullptr;
    Animal** animals = nullptr;
    bool* has_moved = nullptr;
    WINDOW* load_window = nullptr;
    WINDOW* map_outer = nullptr;
    WINDOW* map_inner = nullptr;
    WINDOW* map_info = nullptr;

    // Initialization & Lifecycle Helpers
    /**
     * Allocates the initial ncurses window used for selecting and loading a map
     * file.
     */
    void generate_load_window();
    /**
     * Destroys load_window and initializes the split-screen ncurses windows
     * (map_outer, map_inner, and map_info) with borders and headers.
     */
    void generate_game_windows();
    /**
     * Prompts the player inside load_window to choose one of the three preset
     * map files (1-3) and updates map_filename.
     */
    void set_filename();
    /**
     * Allocates the Map object and loads map_filename, displaying detailed
     * format error codes in load_window and re-prompting until loading succeeds.
     */
    void generate_map();
    /**
     * Builds a directed 4-connected grid graph (North, East, South, West) whose
     * vertices correspond 1-to-1 with the loaded map tiles.
     */
    void generate_graph();
    /**
     * Prompts the player to select a spawn mode (random 4, user-placed 4, or
     * random count up to 1/50th of map tiles), allocates the animals and
     * has_moved arrays, and places each animal on a valid tile.
     */
    void spawn_animals();
    /**
     * Deallocates map, g, all Animal instances, animals, and has_moved, resets
     * their pointers to nullptr, and destroys the split-screen ncurses windows.
     */
    void clean_up();
    /**
     * Executes the full two-stage initialization sequence (load window, map
     * selection, map parsing, graph construction, split game windows, animal
     * spawning, and initial map rendering) to start or restart a simulation.
     */
    void reset();
    
    // Validation & Input Helpers
    /**
       * Generates a pseudo-random integer within an inclusive range.
       *
       * @param min - Minimum possible integer value (inclusive).
       * @param max - Maximum possible integer value (inclusive).
       * @return Random integer between min and max inclusive.
       */
    int random_number(int min = 0, int max = 19) const;
    /**
     * Validates whether a candidate (row, col) tile is in bounds, passable for
     * the given animal species, and unoccupied by previously placed animals.
     *
     * @param current_animal - Pointer to the animal being placed or moved.
     * @param current_position_animal - Candidate (row, col) coordinate pair.
     * @param positions - Array of occupied (row, col) coordinate pairs to check against.
     * @param placed_count - Number of valid entries currently in positions.
     * @return True if the tile is in bounds, traversable, and unoccupied; false otherwise.
     */
    bool is_valid_spawn(Animal* current_animal, std::pair<int, int> current_position_animal, const std::pair<int, 
        int>* positions, int placed_count) const; 
    /**
     * Parses a coordinate string formatted as "(r,c)" into integer row and
     * column values.
     *
     * @param input - Raw user input string expected in "(r,c)" format.
     * @param r - Output parameter populated with the parsed row index on success.
     * @param c - Output parameter populated with the parsed column index on success.
     * @return True if parentheses, comma, and integer values parsed validly; false otherwise.
     */
    bool parse_coordinates(const std::string& input, int& r, int& c) const;
    
    // Pathfinding & Movement Helpers
    /**
     * Updates all directed edge weights in the graph for the active animal's
     * terrain transition costs, setting edges into tiles occupied by other
     * animals to INT_MAX.
     *
     * @param current_animal_index - Index in animals of the animal preparing to move.
     */
    void apply_animal_weights(int current_animal_index);
    /**
     * Reconstructs a forward source-to-target vertex path array from Dijkstra's
     * predecessor array and deallocates the predecessor array.
     *
     * @param path - Pair containing a path-found flag and the predecessor array pi.
     * @param target - Destination vertex ID in the graph.
     * @return Pair containing a dynamically allocated forward path array and its
     *         vertex count, or {nullptr, 0} if no path exists.
     */
    std::pair<int*,int> reconstruct_path(const std::pair<bool, int*> path, int target);
    /**
     * Steps the selected animal one tile at a time along reconstructed_path on
     * each spacebar press, redraws the map after each step, and frees the path
     * array when finished.
     *
     * @param current_animal_index - Index in animals of the animal being moved.
     * @param reconstructed_path - Pair containing the forward vertex path array and its length.
     */
    void move_animal(int current_animal_index, std::pair<int*, int> reconstructed_path);
    /**
     * Computes the shortest valid path for the selected animal to vertex v using
     * Dijkstra's algorithm and either animates movement along the path or
     * displays an error in map_info if unreachable.
     *
     * @param current_animal_index - Index in animals of the animal to move.
     * @param v - Destination vertex ID in the graph.
     */
    void navigate_to_target(int current_animal_index, int v);
    /**
     * Prompts the player in map_info to choose an unmoved animal and a valid,
     * unoccupied target (r,c) destination on the map.
     *
     * @return Pair containing {selected_animal_index, target_vertex_id}.
     */
    std::pair<int, int> select_target_location();
    /**
     * Runs the main simulation loop, letting each animal move once per round and
     * prompting the player to either restart a new simulation or exit.
     */
    
    // Display Helpers
    /**
     * Clears map_info, redraws its box border, and prints the centered "Game Info"
     * header.
     */
    void reset_info_window();
    void display_map();
   
    
    
public:
    // Constructors & Destructor
    /**
     * Constructs the AnimalCrossing controller and launches the initial game
     * setup sequence via reset().
     */
    AnimalCrossing();
    /**
     * Destructor that frees all dynamically allocated simulation objects and
     * destroys the ncurses game windows via clean_up().
     */
    ~AnimalCrossing();
    
    // Main Simulation Entry Point
    void game_loop();
    std::string get_filename();
};


#endif //CSCI115_ANIMALCROSSING_H
