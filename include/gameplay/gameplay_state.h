#pragma once
#include <raylib.h>
#include <gameplay/gameplay_main.h>

typedef struct {
	level levels[10];
	int levels_count;
	int level;
	bool instruction_poped_up;
} gameplay_state;

extern gameplay_state gpstate;
