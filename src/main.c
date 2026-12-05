#include <raylib.h>
#include <game_state.h>
#include <mainmenu.h>

game_state gstate;
int main() {
	// initial window setup
	InitWindow(1024, 512, "blendjam_game");
	SetExitKey(0);
	SetTargetFPS(60);

	// setting up the state variables
	gstate.current_scene = SCENE_MAINMENU;
	gstate.player_name[0] = '\0';
	
	while (!WindowShouldClose()) {
		// main game loop
		BeginDrawing();
			ClearBackground(WHITE);
			switch (gstate.current_scene) { 
				case SCENE_MAINMENU:
					draw_mainmenu();
					break;
				case SCENE_GAME:
					break;
				case SCENE_CREDITS:
					break;
			}
		EndDrawing();
	}

	return 0;
}
