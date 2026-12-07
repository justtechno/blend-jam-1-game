#include <gameplay/gameplay_state.h>
#include <gameplay/gameplay_main.h>
#include <game_state.h>
#include <raylib.h>
#include <raymath.h>
#include <math.h>
#include <stdio.h>
#include <helper.h>

void gameplay_iterate() { 
	int current_level = gpstate.level;
	if (IsKeyPressed(KEY_SPACE)) {
		if (gpstate.levels[current_level].active_camera < 4) {
			gpstate.levels[current_level].active_camera++;
		} else {
			gpstate.levels[current_level].active_camera = 0;
		}
	}
	
	int current_camera = gpstate.levels[current_level].active_camera;
	float rotation_speed = 2.0f;
	float zoom_speed = 10.0f;
	if (IsKeyDown(KEY_W)) { gpstate.levels[current_level].camera_angles[current_camera].phi += rotation_speed * dt; }
	if (IsKeyDown(KEY_S)) { gpstate.levels[current_level].camera_angles[current_camera].phi -= rotation_speed * dt; }
	if (IsKeyDown(KEY_A)) { gpstate.levels[current_level].camera_angles[current_camera].theta += rotation_speed * dt; }
	if (IsKeyDown(KEY_D)) { gpstate.levels[current_level].camera_angles[current_camera].theta -= rotation_speed * dt; }
	if (IsKeyDown(KEY_Z) && gpstate.levels[current_level].cameras[current_camera].fovy >= 30.0f) {
		gpstate.levels[current_level].cameras[current_camera].fovy -= zoom_speed * dt;
	}
	if (IsKeyUp(KEY_Z) && gpstate.levels[current_level].cameras[current_camera].fovy <= 45.0f ) {
		gpstate.levels[current_level].cameras[current_camera].fovy += zoom_speed * dt;
	}

	Vector3 dir;
	dir.x = cosf(gpstate.levels[current_level].camera_angles[current_camera].phi) * sinf(gpstate.levels[current_level].camera_angles[current_camera].theta);
	dir.y = sinf(gpstate.levels[current_level].camera_angles[current_camera].phi);
	dir.z = cosf(gpstate.levels[current_level].camera_angles[current_camera].phi) * cosf(gpstate.levels[current_level].camera_angles[current_camera].theta);
	gpstate.levels[current_level].cameras[current_camera].target = Vector3Add(gpstate.levels[current_level].cameras[current_camera].position, dir);
	
	char text[256];
	sprintf(text, "OPERATOR - %s\nCAMERA - %s\nSEE CONTROLS INSTRUCTION BY PRESSING F1", gstate.player_name, gpstate.levels[current_level].camera_names[current_camera]);
	BeginMode3D(gpstate.levels[current_level].cameras[current_camera]);
		DrawPlane((Vector3){0, 0, 0}, (Vector2){.x = 10000, .y = 10000}, GetColor(0xA8A8A8ff));
		DrawCube((Vector3){.x = 10.0f, .y = 0.0f, .z = 10.0f}, 1, 1, 1, WHITE); 
	EndMode3D();
	DrawText(text, 0, 0, 15.0f, GetColor(0x00E02Fff));
}
