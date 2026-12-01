#include "NcursesIO.h"

// =============================================================================
// 1. Replacement for std::cout << text  -->  print_text(win, r, c, text)
// =============================================================================
void print_text(WINDOW* win, int r, int c, const std::string& text) {
    int max_width = 0;                                          // Maximum characters that fit before the right window border.

    if (win == nullptr) {                                       // Guards against null window pointers.
        return;
    }

    max_width = getmaxx(win) - c - 1;                           // Leaves 1 column for the right box() border.
    if (max_width > 0) {                                        // Ensures there is printable space inside the window.
        mvwaddnstr(win, r, c, text.c_str(), max_width);         // Prints up to max_width chars at (r, c) without breaking the border.
    }
    wrefresh(win);                                              // Refreshes 'win' so the text appears on screen immediately.
}	

// =============================================================================
// 2. Replacement for std::cerr << text  -->  print_error(win, r, c, text)
// =============================================================================
void print_error(WINDOW* win, int r, int c, const std::string& message) {
    int max_width = 0;                                          // Maximum characters that fit before the right window border.

    if (win == nullptr) {                                       // Guards against null window pointers.
        return;
    }

    max_width = getmaxx(win) - c - 1;                           // Leaves 1 column for the right box() border.
    if (max_width <= 0) {                                       // Guards against out-of-bounds column offsets.
        return;
    }

    if (has_colors()) {                                         // Checks if ncurses color support is enabled.
        wattron(win, COLOR_PAIR(1) | A_BOLD);                   // Enables red bold styling (Pair 1) on 'win'.
        mvwaddnstr(win, r, c, message.c_str(), max_width);      // Prints up to max_width chars in bold red without breaking the border.
        wattroff(win, COLOR_PAIR(1) | A_BOLD);                  // Disables red bold styling so subsequent prints use normal text.
    } else {                                                    // Fallback if terminal does not support colors.
        mvwaddnstr(win, r, c, message.c_str(), max_width);      // Prints plain error message clipped safely inside the right border.
    }
    wrefresh(win);                                              // Refreshes 'win' immediately (mimicking unbuffered std::cerr).
}

// =============================================================================
// 3. Replacement for std::getline(std::cin, str)  -->  read_line(win, r, c)
// =============================================================================
std::string read_line(WINDOW* win, int r, int c) {
    char buffer[MAX_INPUT_LEN + 1] = {0};                       // Fixed C-string buffer initialized to all null characters.
    std::string result = "";                                    // C++ string returned to caller for seamless std::stoi / parse_coordinates use.
    int allowed_len = MAX_INPUT_LEN;                            // Caps input length so typing never overwrites the right border.

    if (win == nullptr) {                                       // Guards against null window pointers.
        return result;
    }

    if (getmaxx(win) - c - 1 < allowed_len) {                   // Checks remaining columns between 'c' and the right box() border.
        allowed_len = getmaxx(win) - c - 1;                     // Clamps input length to fit inside 'win' (e.g., info_win vs load_win).
    }
    if (allowed_len < 1) {                                      // Guards against invalid starting column positions.
        return result;
    }

    echo();                                                     // Turns ON keyboard echo so the user sees characters as they type.
    curs_set(1);                                                // Turns ON the visible terminal cursor while typing input.

    mvwgetnstr(win, r, c, buffer, allowed_len);                 // Moves cursor to (r, c) and reads at most allowed_len chars until Enter.

    noecho();                                                   // Turns OFF keyboard echo once input is submitted.
    curs_set(0);                                                // Hides the terminal cursor again for clean board rendering.

    result = buffer;                                            // Copies C-string buffer into std::string.
    return result;
}

// =============================================================================
// 4. Spacebar Step Wait  -->  wait_for_spacebar(win)
// =============================================================================
void wait_for_spacebar(WINDOW* win) {
    int key = 0;                                                // Stores the integer key code returned by wgetch.

    if (win == nullptr) {                                       // Guards against null window pointers.
        return;
    }

    noecho();                                                   // Ensures pressed keys are not printed onto the screen.
    curs_set(0);                                                // Keeps cursor hidden while waiting for spacebar.

    while (key != ' ') {                                        // Loops  until the user presses the spacebar (' ').
        key = wgetch(win);                                      // Reads a single raw keystroke immediately without waiting for Enter.
    }
}

// =============================================================================
// 5. Replacement for Map::display(...)  -->  Map & Animal Color Rendering
// =============================================================================
int terrain_to_index(char tile) {
    int index = 1;                                                // Defaults to Plain (index 1).
    if (tile == '^') {                                          // High Mountain
        index = 0;
    } else if (tile == ' ') {                                   // Plain
        index = 1;
    } else if (tile == '"') {                                   // Forest
        index = 2;
    } else if (tile == '.') {                                   // Desert
        index = 3;
    } else if (tile == '~') {                                   // Ocean
        index = 4;
    }
    return index;
}

int animal_to_index(char animal_type) {
    int index = 0;                                                // Defaults to Monkey (index 0).
    if (animal_type == 'M') {                                   // Monkey
        index = 0;
    } else if (animal_type == 'B') {                            // Bird
        index = 1;
    } else if (animal_type == 'F') {                            // Fish
        index = 2;
    } else if (animal_type == 'G') {                            // Frog
        index = 3;
    }
    return index;
}

void draw_map_tile(WINDOW* map_inner, int r, int c, char terrain_char, char animal_type) {
    int screen_r = 1 + r;                                       // +1 offset skips the top border row (row 0) of map_inner.
    int screen_c = 1 + (c * TILE_CHAR_WIDTH);                   // +1 offset skips the left border col (col 0); *2 spaces tiles into squares.
    int terrain_index = terrain_to_index(terrain_char);                 // Maps terrain char to 0..4.
    int animal_index = 0;                                              // Holds animal color offset 0..3 if an animal is present.
    int pair_id = 0;                                            // Computed ncurses COLOR_PAIR ID.

    if (map_inner == nullptr) {                                 // Guards against null window pointers.
        return;
    }

    if (animal_type != '\0') {                                  // Checks if an active animal occupies cell (r, c).
        animal_index = animal_to_index(animal_type);                   // Gets animal index (0=M, 1=B, 2=F, 3=G).
        pair_id = 10 + (animal_index * 5) + terrain_index;                     // Preserves underlying terrain background while coloring the animal symbol.
        wattron(map_inner, COLOR_PAIR(pair_id) | A_BOLD);       // Activates animal-on-terrain color pair with bold brightness.
        mvwprintw(map_inner, screen_r, screen_c, " %c", animal_type); // Draws leading space + animal symbol at (screen_r, screen_c).
        wattroff(map_inner, COLOR_PAIR(pair_id) | A_BOLD);      // Deactivates color attribute after drawing cell.
    } else {                                                    // No animal on cell (r, c); draw empty terrain tile.
        pair_id = 2 + terrain_index;                                    // Selects terrain pair ID (2..6).
        wattron(map_inner, COLOR_PAIR(pair_id) | A_BOLD);       // Activates terrain color pair with bold foreground symbol.
        mvwprintw(map_inner, screen_r, screen_c, " %c", terrain_char); // Draws leading space + terrain symbol at (screen_r, screen_c).
        wattroff(map_inner, COLOR_PAIR(pair_id) | A_BOLD);      // Deactivates color attribute after drawing cell.
    }
}

void draw_map_headers(WINDOW* map_outer, WINDOW* map_inner, int total_rows, int total_cols) {
    int header_r = 1;                                           // Row 1 inside map_outer holds column coordinate labels (0..19).
    int header_c_start = INNER_MAP_START_C + 1;                 // Aligns column labels directly over the tiles inside map_inner.
    int label_col = 1;                                          // Cols 1-2 inside map_outer hold row coordinate labels (0..19).
    int row_offset = INNER_MAP_START_R + 1;                     // Aligns row labels with rows 1..20 inside map_inner.

    if (map_outer == nullptr || map_inner == nullptr) {         // Guards against null window pointers.
        return;
    }

    werase(map_outer);                                          // Clears previous frame contents from map_outer without screen flicker.
    werase(map_inner);                                          // Clears previous frame contents from map_inner without screen flicker.

    box(map_outer, 0, 0);                                       // Draws outer border around map_outer.
    box(map_inner, 0, 0);                                       // Draws inner border around map_inner.

    for (int c = 0; c < total_cols; c++) {                      // Draws column numbers 0..19 along the top header row.
        mvwprintw(map_outer, header_r, header_c_start + (c * TILE_CHAR_WIDTH), "%2d", c);
    }

    for (int r = 0; r < total_rows; r++) {                      // Draws row numbers 0..19 down the left coordinate column.
        mvwprintw(map_outer, row_offset + r, label_col, "%2d", r);
    }
}

// =============================================================================
// 6. Window Lifecycle Helpers
// =============================================================================
void destroy_window(WINDOW*& win) {
    if (win != nullptr) {                                       // Checks that the window pointer is active before deleting.
        werase(win);                                            // Wipes all characters drawn inside the window.
        wrefresh(win);                                          // Flushes the erased window so no ghost characters remain on screen.
        delwin(win);                                            // Frees the ncurses WINDOW structure memory.
        win = nullptr;                                          // Resets pointer to nullptr to prevent dangling pointer access.
    }
}

void clear_window(WINDOW* win) {
    if (win != nullptr) {                                       
        werase(win);                                            // Clears all characters inside 'win'.
        box(win, 0, 0);                                         // Redraws the outer border wiped by werase().
        wrefresh(win);                                          // Refreshes 'win' immediately so the clean window appears on screen.
    }
}
