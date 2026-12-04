#include <raylib.h>

int main() {
	// initial window setup
	InitWindow(1024, 512, "blendjam_game");
	SetExitKey(0);
	SetTargetFPS(60);
	
	while (!WindowShouldClose()) {
		// main game loop
		BeginDrawing();
			ClearBackground(BLACK);
		EndDrawing();
	}

	return 0;
}
