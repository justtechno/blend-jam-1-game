#pragma once
#include <raylib.h>


typedef enum {
	SCENE_MAINMENU,
	SCENE_CREDITS,
	SCENE_GAME,
} scene;

typedef struct {
	scene current_scene;
	char player_name[64];
} game_state;

extern game_state gstate;
