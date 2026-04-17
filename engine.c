/*  Created:  2026-04-14
 *  Modified: 2026-04-17
 */

#include "engine.h"
#include <ncurses.h>

int CURRENT_ROOM = 1;
int SPC[11] = {'w', 'w', 's', 's', 'a', 'd', 'a', 'd', 'b', 'a'};
unsigned char encoded_flag[] = {0x1d, 0x72, 0x06, 0x7d, 0x07, 0x68, 0x0f,
                                0x50, 0x33, 0x5b, 0x3a, 0x57, 0x27, 0x5a};

typedef struct Player {
    int x, y;
    bool vis;
} Player;

WINDOW *engine_init(void) {
    // Set locate to default
    setlocale(LC_ALL, "");

    // Generate window + attributes
    WINDOW *root = initscr();
    refresh();
    cbreak();
    noecho();
    noqiflush();

    return root;
}

void engine_destroy(WINDOW *root) {
    delwin(root);
    endwin();
}

void engine_run(void) {
    int i;
    int in;
    int *buf = (int *)malloc(sizeof(int) * 11);
    unsigned char *decoded_flag =
        (unsigned char *)malloc(strlen((char *)encoded_flag));
    char *flag;

    while (1) {  // event loop
        WINDOW *title_win = newwin(TITLE_ROWS, TITLE_COLS, 0, 0);
        struct timespec delay = {.tv_sec = 0, .tv_nsec = 50000000L};

        if (title_win == NULL) {
            printf("Failed to allocate title_win.\n");
        }

        // Print out the title

        for (i = 0; i < 10; ++i) {
            mvwprintw(title_win, i, 5, "%s\n", title[i]);
            nanosleep(&delay, NULL);
            wrefresh(title_win);
        }

        mvwprintw(title_win, 15, 25, "Press <ENTER> to start a new game.");
        mvwprintw(title_win, 17, 20,
                  "(C) 2026 Cyber @ UCI. All rights reserved.");

        wrefresh(title_win);

        while ((in = tolower(wgetch(title_win))) != '\n') {
            if (in == 'w') {
                printf("True");
                buf[0] = in;
                for (int i = 1; i < 11; ++i) {
                    in = tolower(wgetch(title_win));
                    buf[i] = in;
                }

                for (int i = 0; i < 11; ++i) {
                    if (buf[i] != SPC[i]) {
                        break;
                    }
                }

                CURRENT_ROOM = 2;
                break;
            }
        }

        werase(title_win);
        wrefresh(title_win);
        delwin(title_win);

        WINDOW *room_win = newwin(1, 20, 0, 0);
        WINDOW *view_win = newwin(VIEW_ROWS, VIEW_COLS, 1, 0);
        WINDOW *menu_win = newwin(MENU_ROWS, MENU_COLS, VIEW_ROWS + 1, 0);
        WINDOW *game_wins[] = {room_win, view_win, menu_win};

        Player player = {.x = 7, .y = 6, .vis = true};
        room1[player.y][player.x] = '@';

        box(view_win, 0, 0);
        box(menu_win, 0, 0);

        do {
            mvwprintw(menu_win, 4, 2,
                      "W: Up, S: Down, A: Left, D: Right, "
                      "X: Quit");
            mvwprintw(menu_win, 5, 2, "Inventory:");

            wrefresh_game_wins(game_wins, 3);

            switch (CURRENT_ROOM) {
                case 1:
                    mvwprintw(room_win, 0, 0, " ▓▓▒▒░░ Dungeon");
                    wrefresh_game_wins(game_wins, 3);
                    refresh_room(view_win, room1);
                    move_player(&player, room1);
                    refresh_room(view_win, room1);
                    wrefresh_game_wins(game_wins, 3);
                    break;
                case 2:
                    for (int i = 0, prev = 75; i < strlen((char *)encoded_flag);
                         i++) {
                        decoded_flag[i] = encoded_flag[i] ^ prev;
                        prev = decoded_flag[i];
                    }

                    flag = (char *)decoded_flag;

                    mvwprintw(room_win, 0, 0, " ▓▓▒▒░░ Shop");
                    mvwprintw(menu_win, 4, 2,
                              "W: Up, S: Down, A: Left, D: Right, "
                              "X: Quit");
                    mvwprintw(menu_win, 5, 2, "zot{%s}", flag);
                    wrefresh_game_wins(game_wins, 3);
                    refresh_room(view_win, room2);
                    wrefresh_game_wins(game_wins, 3);
                    break;
                case 3:
                    mvwprintw(room_win, 0, 0, " ▓▓▒▒░░ Boss Room");
                    wrefresh_game_wins(game_wins, 3);
                    refresh_room(view_win, room3);
                    wrefresh_game_wins(game_wins, 3);
                    break;
            }

            wrefresh_game_wins(game_wins, 3);
        } while (tolower(getch()) != 'x');

        werase_game_wins(game_wins, 3);
        wrefresh_game_wins(game_wins, 3);
        del_game_wins(game_wins, 3);

        free(decoded_flag);
        free(buf);
        return;
    }
}

void del_game_wins(WINDOW *wins[], int n) {
    for (int i = 0; i < n; ++i) {
        delwin(wins[i]);
    }
}

void werase_game_wins(WINDOW *wins[], int n) {
    for (int i = 0; i < n; ++i) {
        werase(wins[i]);
    }
}

void wrefresh_game_wins(WINDOW *wins[], int n) {
    for (int i = 0; i < n; ++i) {
        wrefresh(wins[i]);
    }
}

void refresh_room(WINDOW *view, char room[13][150]) {
    for (int i = 1; i < 14; ++i) {
        mvwaddstr(view, i, 1, room[i]);
    }

    wrefresh(view);
}

void move_player(Player *p, char room[13][150]) {
    int in;
    while ((in = tolower(getch())) != 'x') {
        switch (in) {
            case 'w':
                if (room[p->y - 1][p->x] == '#') {
                    return;
                }

                room[p->y][p->x] = ' ';
                room[--p->y][p->x] = '@';
                break;
            case 'a':
                if (room[p->y][p->x - 1] == '#') {
                    return;
                }

                room[p->y][p->x] = ' ';
                room[p->y][--p->x] = '@';
                break;
            case 's':
                if (room[p->y + 1][p->x] == '#') {
                    return;
                }

                room[p->y][p->x] = ' ';
                room[++p->y][p->x] = '@';
                break;
            case 'd':
                if (room[p->y][p->x + 1] == '#') {
                    return;
                }

                room[p->y][p->x] = ' ';
                room[p->y][++p->x] = '@';
                break;
        }

        return;
    }
}
