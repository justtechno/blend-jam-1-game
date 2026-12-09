#include <raylib.h>
#include <raymath.h>
#include <game_state.h>
#include <mainmenu.h>
#include <helper.h>
#include <gameplay/gameplay_state.h>
#include <gameplay/gameplay_main.h>
#ifdef PLATFORM_WEB
	#include <emscripten/emscripten.h>
#endif
#define RLIGHTS_IMPLEMENTATION
#include <rlights.h>

float dt;

game_state gstate;
gameplay_state gpstate = {
	.levels_count = 1,
	.level = 0,
	.instruction_poped_up = false,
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
					.position =	(Vector3){.x = 0.0f, .y = 70.0f, .z = 0.0f},
					.target   = (Vector3){.x = 10.0f, .y = 10.0f, .z = 10.0f},
					.up		  =	(Vector3){.x = 0.0f, .y = 1.0f, .z = 0.0f},
					.fovy	  = 45.0f,
					.projection = CAMERA_PERSPECTIVE,
				},
				(Camera3D){
					.position =	(Vector3){.x = 1250.0f, .y = 90.0f, .z = 0.0f},
					.target   = (Vector3){.x = 90.0f, .y = 0.0f, .z = 10.0f},
					.up		  =	(Vector3){.x = 0.0f, .y = 1.0f, .z = 0.0f},
					.fovy	  = 45.0f,
					.projection = CAMERA_PERSPECTIVE,
				},
				(Camera3D){
					.position =	(Vector3){.x = 0.0f, .y = 90.0f, .z = 1250.0f},
					.target   = (Vector3){.x = -90.0f, .y = 0.0f, .z = 0.0f},
					.up		  =	(Vector3){.x = 0.0f, .y = 1.0f, .z = 0.0f},
					.fovy	  = 45.0f,
					.projection = CAMERA_PERSPECTIVE,
				},
				(Camera3D){
					.position =	(Vector3){.x = 0.0f, .y = 90.0f, .z = -1250.0f},
					.target   = (Vector3){.x = 10.0f, .y = 0.0f, .z = 10.0f},
					.up		  =	(Vector3){.x = 0.0f, .y = 1.0f, .z = 0.0f},
					.fovy	  = 45.0f,
					.projection = CAMERA_PERSPECTIVE,
				},
			},
			.camera_names = {
				"MAIN",
				"HALLWAY-1", 
				"HALLWAY-2",
				"HALLWAY-3"
			},
			.camera_movement = false,
			.walls = { {} },
		}
	},
};

#ifdef PLATFORM_DESKTOP
#	define FSPATH "shaders/glsl330/lighting.fs"
#	define VSPATH "shaders/glsl330/lighting.vs"
#else
#	define FSPATH "shaders/glsl100/lighting.fs"
#	define VSPATH "shaders/glsl100/lighting.vs"
#endif

const char vs_code[] = {
#embed VSPATH
, '\0'
};

const char fs_code[] = {
#embed FSPATH
, '\0'
};

Shader shader_light;
Light lights[MAX_LIGHTS];

void update() {
	dt = GetFrameTime();
	BeginDrawing();
	for (int i = 0; i < MAX_LIGHTS; i++) {
		UpdateLightValues(shader_light, lights[i]);
	}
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
	shader_light = LoadShaderFromMemory(vs_code, fs_code);
	shader_light.locs[SHADER_LOC_VECTOR_VIEW] = GetShaderLocation(shader_light, "viewPos");
	shader_light.locs[SHADER_LOC_MATRIX_NORMAL] = GetShaderLocation(shader_light, "matNormal");
	shader_light.locs[SHADER_LOC_MATRIX_MODEL] = GetShaderLocation(shader_light, "matModel");
	int ambient_loc = GetShaderLocation(shader_light, "ambient");
	SetShaderValue(shader_light, ambient_loc, (float[4]){ 2.2f, 2.2f, 2.2f, 1.0f }, SHADER_UNIFORM_VEC4);

	// light sources
	Color light = (Color){255, 255, 255, 125};
	lights[0] = CreateLight(LIGHT_POINT, (Vector3){.x = 0, .y = 80, .z = 0}, Vector3Zero(), light, shader_light);
	lights[1] = CreateLight(LIGHT_POINT, (Vector3){.x = 1250, .y = 80, .z = 0}, Vector3Zero(), light, shader_light);
	lights[2] = CreateLight(LIGHT_POINT, (Vector3){.x = 0, .y = 80, .z = 1250}, Vector3Zero(), light, shader_light);
	lights[3] = CreateLight(LIGHT_POINT, (Vector3){.x = 0, .y = 80, .z = -1250}, Vector3Zero(), light, shader_light);
	lights[0].enabled = true; lights[0].radius = 1000.0f;
	lights[1].enabled = true; lights[1].radius = 1000.0f;
	lights[2].enabled = true; lights[2].radius = 1000.0f;
	lights[3].enabled = true; lights[3].radius = 1000.0f;
  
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
