
#ifndef PROJECT_NCURSES_NCURSESIO_H
#define PROJECT_NCURSES_NCURSESIO_H

#ifdef _WIN32
         #include <curses.h>
     #else
         #include <ncurses.h>
#endif
#include <string>

// =============================================================================
// Layout Constants (Using r = row, c = col instead of magic numbers)
// =============================================================================

const int LOAD_ROWS = 24;
const int LOAD_COLS = 80;
const int LOAD_HEADER_R = 0;
const int LOAD_HEADER_C = LOAD_COLS - 7; //Length of Header message is 15 chhars.
const int LOAD_START_R = 0;
const int LOAD_START_C = 0;


const int OUTER_MAP_ROWS = 25;
const int OUTER_MAP_COLS = 47;
const int OUTER_MAP_START_R = 0;
const int OUTER_MAP_START_C = 0;

const int INNER_MAP_ROWS = 22;
const int INNER_MAP_COLS = 42;
const int INNER_MAP_START_R = 2;
const int INNER_MAP_START_C = 4;

const int INFO_WIN_ROWS = 25;
const int INFO_WIN_COLS = 34;
const int INFO_WIN_START_R = 0;
const int INFO_WIN_START_C = 46; // Overlaps col 46 of map_outer for a single shared border

const int TILE_CHAR_WIDTH = 2;   // Each map tile renders as 2 characters: " ^", " M", etc.
const int MAX_INPUT_LEN = 63;    // Maximum characters read by mvwgetnstr

// =============================================================================
// Console I/O Replacement Declarations (std::cout, std::cerr, std::getline)
// =============================================================================
void print_text(WINDOW* win, int r, int c, const std::string& text);
void print_error(WINDOW* win, int r, int c, const std::string& message);
std::string read_line(WINDOW* win, int r, int c);
void wait_for_spacebar(WINDOW* win);

// =============================================================================
// Map & Animal Color Rendering Declarations
// =============================================================================
int terrain_to_index(char tile);
int animal_to_index(char animal_type);
void draw_map_cell(WINDOW* map_inner, int r, int c, char terrain_char, char animal_type);
void draw_map_headers(WINDOW* map_outer, WINDOW* map_inner, int total_rows, int total_cols);

// =============================================================================
// Window Lifecycle Declarations
// =============================================================================
void clear_window(WINDOW* win);
void destroy_window(WINDOW*& win);

#endif // PROJECT_NCURSES_NCURSESIO_H
