/*  Created:  2026-04-14
 *  Modified: 2026-04-17
 */

#ifndef ZOT_ENGINE_H
#define ZOT_ENGINE_H

#include <ctype.h>
#include <locale.h>
#include <ncurses.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "map.h"
#include "title.h"

#define TITLE_ROWS 20
#define TITLE_COLS 150
#define VIEW_ROWS 14
#define VIEW_COLS 50
#define MENU_ROWS 7
#define MENU_COLS 85

extern int CURRENT_ROOM;
extern int SPC[11];
extern unsigned char encoded_flag[];
typedef struct Player Player;

void engine_destroy(WINDOW *root);
WINDOW *engine_init(void);
void engine_run(void);

void refresh_room(WINDOW *view, char room[13][150]);

void del_game_wins(WINDOW *wins[], int n);
void werase_game_wins(WINDOW *wins[], int n);
void wrefresh_game_wins(WINDOW *wins[], int n);

void move_player(Player *p, char room[13][150]);

#endif  // ZOT_ENGINE_H
