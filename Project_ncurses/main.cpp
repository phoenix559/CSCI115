#include "Map.h"
#include "Animal.h"
#include <cstdlib>
#include <ctime>
#include "../Lab 11/Graph.h"
#include "AnimalCrossing.h"
#include "NcursesIO.h"
#ifdef _WIN32
         #include <curses.h>
     #else
         #include <ncurses.h>
#endif

void init_colors() {
    if (!has_colors()) {
        return;
    }
    start_color();
    use_default_colors();

    // Pair 1: Bold Red Error Text
    init_pair(1, COLOR_RED, -1);

    if (COLORS >= 256) {
        // Empty Terrain Pairs (2..6)
        init_pair(2, 254, 94);   // Mountain ('^')
        init_pair(3, 194, 65);   // Plain (' ')
        init_pair(4, 120, 22);   // Forest ('"')
        init_pair(5, 94, 179);   // Desert ('.')
        init_pair(6, 87, 18);    // Ocean ('~')

        // Animal-on-Terrain Pairs: 10 + (animal_index * 5) + terrain_index
        // Monkey (0): Pure White
        init_pair(10, 255, 94);
        init_pair(11, 255, 65);
        init_pair(12, 255, 22);
        init_pair(13, 255, 179);
        init_pair(14, 255, 18);

        // Bird (1): Electric Cyan
        init_pair(15, 51, 94);
        init_pair(16, 51, 65);
        init_pair(17, 51, 22);
        init_pair(18, 51, 179);
        init_pair(19, 51, 18);

        // Fish (2): Bright Orange
        init_pair(20, 208, 94);
        init_pair(21, 208, 65);
        init_pair(22, 208, 22);
        init_pair(23, 208, 179);
        init_pair(24, 208, 18);

        // Frog (3): Bright Gold
        init_pair(25, 226, 94);
        init_pair(26, 226, 65);
        init_pair(27, 226, 22);
        init_pair(28, 226, 179);
        init_pair(29, 226, 18);
    }
    else {
        // 8-Color Fallback
        init_pair(2, COLOR_WHITE, COLOR_RED);
        init_pair(3, COLOR_WHITE, COLOR_BLACK);
        init_pair(4, COLOR_GREEN, COLOR_GREEN);
        init_pair(5, COLOR_BLACK, COLOR_YELLOW);
        init_pair(6, COLOR_CYAN, COLOR_BLUE);

        int animal_fg[4] = {COLOR_WHITE, COLOR_CYAN, COLOR_MAGENTA, COLOR_YELLOW};
        int terrain_bg[5] = {COLOR_RED, COLOR_BLACK, COLOR_GREEN, COLOR_YELLOW, COLOR_BLUE};

        for (int a = 0; a < 4; a++) {
            for (int t = 0; t < 5; t++) {
                init_pair(10 + (a * 5) + t, animal_fg[a], terrain_bg[t]);
            }
        }
    }
}

int main() {
    std::srand(std::time(nullptr));

    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    refresh();
    init_colors();

    {
        AnimalCrossing game;
        game.game_loop();
    }

    endwin();
    return 0;
}
