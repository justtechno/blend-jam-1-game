#include <raylib.h>
#include <game_state.h>
#include <mainmenu.h>
#ifdef PLATFORM_WEB
	#include <emscripten/emscripten.h>
#endif

game_state gstate;

void update() {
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

int main() {
	// initial window setup
	InitWindow(1024, 512, "blendjam_game");
	SetExitKey(0);

	// setting up the state variables
	gstate.current_scene = SCENE_MAINMENU;
	gstate.player_name[0] = '\0';
	#ifdef PLATFORM_WEB	
	emscripten_set_main_loop(update, 0, 1);
	#else
	SetTargetFPS(60);
	while (!WindowShouldClose()) {
		update();
	}
	#endif

	return 0;
}
