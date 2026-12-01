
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
/**
 * Prints a string at (r, c) inside the target window, clipping output at the
 * right box border and refreshing the window immediately.
 *
 * @param win - Target ncurses window pointer (no-op if nullptr).
 * @param r - Vertical row coordinate inside win.
 * @param c - Horizontal starting column coordinate inside win.
 * @param text - String to display.
 */
void print_text(WINDOW* win, int r, int c, const std::string& text);
/**
 * Prints an error message in bold red (COLOR_PAIR 1, or plain text if colors
 * are unsupported) at (r, c), clipped safely inside the right border.
 *
 * @param win - Target ncurses window pointer (no-op if nullptr).
 * @param r - Vertical row coordinate inside win.
 * @param c - Horizontal starting column coordinate inside win.
 * @param message - Error message text to display.
 */
void print_error(WINDOW* win, int r, int c, const std::string& message);
/**
 * Temporarily enables keyboard echo and cursor visibility to read a line of
 * user input at (r, c), clamping max length to fit inside the right border.
 *
 * @param win - Target ncurses window pointer (returns empty string if nullptr).
 * @param r - Vertical row coordinate where input begins.
 * @param c - Horizontal column coordinate where input begins.
 * @return User-entered text as a std::string.
 */
std::string read_line(WINDOW* win, int r, int c);
/**
 * Blocks execution with keyboard echo and cursor disabled until the user
 * presses the spacebar (' ').
 *
 * @param win - Ncurses window polled for keystrokes (no-op if nullptr).
 */
void wait_for_spacebar(WINDOW* win);

// =============================================================================
// Map & Animal Color Rendering Declarations
// =============================================================================
/**
 * Maps a map terrain character token to its 0..4 color-pair offset.
 *
 * @param tile - Terrain character token (^, ' ', ", ., or ~).
 * @return Index in 0..4 matching the terrain type (defaults to 1 for Plain).
 */
int terrain_to_index(char tile);
/**
 * Maps an animal species character token to its 0..3 color-pair offset.
 *
 * @param animal_type - Animal token ('M', 'B', 'F', or 'G').
 * @return Index in 0..3 matching the species (defaults to 0 for Monkey).
 */
int animal_to_index(char animal_type);
/**
 * Draws a single 2-character map cell at grid coordinates (r, c) inside
 * map_inner, layering an animal symbol over its terrain background if present.
 *
 * @param map_inner - Bordered inner map window (no-op if nullptr).
 * @param r - Logical grid row index (offset by +1 for the top border).
 * @param c - Logical grid column index (scaled by TILE_CHAR_WIDTH and offset by +1).
 * @param terrain_char - Underlying terrain character at tile (r, c).
 * @param animal_type - Active animal token at (r, c), or '\0' if unoccupied.
 */
void draw_map_tile(WINDOW* map_inner, int r, int c, char terrain_char, char animal_type);
/**
 * Clears map_outer and map_inner, draws box borders on both windows, and
 * renders aligned column and row coordinate labels on map_outer.
 *
 * @param map_outer - Outer map window holding borders and coordinate labels.
 * @param map_inner - Inner map window holding the terrain grid.
 * @param total_rows - Number of map rows to label along the left edge.
 * @param total_cols - Number of map columns to label along the top edge.
 */
void draw_map_headers(WINDOW* map_outer, WINDOW* map_inner, int total_rows, int total_cols);

// =============================================================================
// Window Lifecycle Declarations
// =============================================================================
/**
 * Clears all interior contents of a window without flicker, redraws its box
 * border, and refreshes the window immediately.
 *
 * @param win - Target ncurses window pointer (no-op if nullptr).
 */
void clear_window(WINDOW* win);
/**
 * Erases, refreshes, and deallocates an ncurses window, resetting its
 * pointer reference to nullptr.
 *
 * @param win - Reference to the ncurses WINDOW pointer to destroy.
 */
void destroy_window(WINDOW*& win);

#endif // PROJECT_NCURSES_NCURSESIO_H
