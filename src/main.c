#include <raylib.h>
#include <game_state.h>
#include <mainmenu.h>
#include <helper.h>
#include <gameplay/gameplay_state.h>
#include <gameplay/gameplay_main.h>
#ifdef PLATFORM_WEB
	#include <emscripten/emscripten.h>
#endif

float dt;

game_state gstate;
gameplay_state gpstate = {
	.levels_count = 1,
	.level = 0,
	.levels = {
		(level) {
			.active_camera = 0,
			.camera_angles = {
				(angle){
					.phi = 0.0f,
					.theta = 0.0f,
				},
				(angle){
					.phi = 0.0f,
					.theta = 0.0f,
				},
				(angle){
					.phi = 0.0f,
					.theta = 0.0f,
				},
				(angle){
					.phi = 0.0f,
					.theta = 0.0f,
				},
				(angle){
					.phi = 0.0f,
					.theta = 0.0f,
				},
			},
			.cameras = {
				(Camera3D){
					.position =	(Vector3){.x = 0.0f, .y = 10.0f, .z = 0.0f},
					.target   = (Vector3){.x = 10.0f, .y = 10.0f, .z = 10.0f},
					.up		  =	(Vector3){.x = 0.0f, .y = 1.0f, .z = 0.0f},
					.fovy	  = 45.0f,
					.projection = CAMERA_PERSPECTIVE,
				},
				(Camera3D){
					.position =	(Vector3){.x = 0.0f, .y = 10.0f, .z = 0.0f},
					.target   = (Vector3){.x = 100.0f, .y = 0.0f, .z = 100.0f},
					.up		  =	(Vector3){.x = 0.0f, .y = 1.0f, .z = 0.0f},
					.fovy	  = 45.0f,
					.projection = CAMERA_PERSPECTIVE,
				},
				(Camera3D){
					.position =	(Vector3){.x = 100.0f, .y = 10.0f, .z = 0.0f},
					.target   = (Vector3){.x = 90.0f, .y = 0.0f, .z = 10.0f},
					.up		  =	(Vector3){.x = 0.0f, .y = 1.0f, .z = 0.0f},
					.fovy	  = 45.0f,
					.projection = CAMERA_PERSPECTIVE,
				},
				(Camera3D){
					.position =	(Vector3){.x = 0.0f, .y = 10.0f, .z = 0.0f},
				.target   = (Vector3){.x = -90.0f, .y = 0.0f, .z = 10.0f},
					.up		  =	(Vector3){.x = 0.0f, .y = 1.0f, .z = 0.0f},
					.fovy	  = 45.0f,
					.projection = CAMERA_PERSPECTIVE,
				},
				(Camera3D){
					.position =	(Vector3){.x = 0.0f, .y = 10.0f, .z = 0.0f},
					.target   = (Vector3){.x = 10.0f, .y = 0.0f, .z = 10.0f},
					.up		  =	(Vector3){.x = 0.0f, .y = 1.0f, .z = 0.0f},
					.fovy	  = 45.0f,
					.projection = CAMERA_PERSPECTIVE,
				},
			},
			.camera_names = {
				"MAIN",
				"CONTROL",
				"HALLWAY-1", 
				"HALLWAY-2",
				"HALLWAY-3"
			},
			.camera_movement = false,
		}
	},
};

void update() {
	dt = GetFrameTime();
	BeginDrawing();
	switch (gstate.current_scene) { 
		case SCENE_MAINMENU:
			ClearBackground(WHITE);
			draw_mainmenu();
			break;
		case SCENE_GAME:
			ClearBackground(GetColor(0x80F1FFff));
			gameplay_iterate();
			break;
		case SCENE_CREDITS:
			ClearBackground(WHITE);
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
