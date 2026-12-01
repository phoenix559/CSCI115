#ifndef CSCI115_MAP_H
#define CSCI115_MAP_H
#include <string>
#include "Animal.h"
#ifdef _WIN32
         #include <curses.h>
     #else
         #include <ncurses.h>
#endif

class Map {
private:
    // States and Properties
    int col = 0;
    int row = 0;
    int load_error_code = 0;

    // Owned Pointers
    char* grid = nullptr;

    // Private Helpers
    /**
     * Gets the animal that is at position (row, col) on the map.
     * 
     * @param row - the vertical tile being checked. 
     * @param col - the horizontal tile being checked.
     * @param animals - Pointer to the array of Animal pointers being checked. 
     * @param num_animals - Number of elements in the animals array.
     * @return Pointer to the matching Animal at that position, or null if none is there 
     * (or out of range).
     */
    Animal* get_animal_at(int row, int col, Animal** animals, int num_animals);
    /**
     * Releases dynamically allocated resources and resets internal state so the 
     * object can be safely reinitialized for a new game round or destroyed.   
     */
    void clear();
    
public:
    // Constructors & Destructor
    Map() = default;
    ~Map();
    // Map Operations & Rendering
    /**
     * Opens and parses a map file, validating row dimensions, column widths, and
     * terrain characters before populating the grid.
     *
     * @param filename - Path or name of the map file to load.
     * @return True if the file opened and loaded cleanly, false if opening or
     *         validation failed (check get_error() for the error code).
     */
    bool load_map (const std::string &filename);
    /**
     * Returns the terrain character at map tile (r, c). 
     * 
     * @param r - Vertical row index on the map grid.
     * @param c - Horizontal column index on the map grid.
     * @return Terrain character stored at tile (r, c).
     */
    char get_tile_terrain (int r, int c);
    /**
     * Renders the map terrain tiles and any active animals into the inner map
     * window, then refreshes that window.
     *
     * @param map_inner - Ncurses window where terrain and animal tokens are drawn.
     * @param animals - Array of active Animal pointers, or nullptr to draw terrain only.
     * @param num_animals - Number of elements in the animals array.
     */
    void display(WINDOW* map_inner, Animal** animals = nullptr, int num_animals = 0);

    // Getters
    int get_error() const;
    int get_row() const;
    int get_col() const;
};


#endif //CSCI115_MAP_H
