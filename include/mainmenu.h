#pragma once

void draw_mainmenu();

typedef struct {
	bool edit_mode;
	bool poped_up;
	int deny_count;
} mainmenu_state;

extern mainmenu_state mstate;
