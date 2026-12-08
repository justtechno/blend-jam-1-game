#include <gameplay/gameplay_state.h>
#include <gameplay/gameplay_main.h>
#include <gameplay/gameplay_hud.h>
#include <gameplay/gameplay_objects.h>
#include <rlgl.h>
#include <game_state.h>
#include <raylib.h>
#include <raymath.h>
#include <math.h>
#include <stdio.h>
#include <helper.h>

void gameplay_iterate() { 
	// declarations
	int current_level = gpstate.level;
	float rotation_speed = 1.5f;
	float zoom_speed = 10.0f;

	// camera switching
	if (IsKeyPressed(KEY_SPACE) && !gpstate.instruction_poped_up) {
		if (gpstate.levels[current_level].active_camera < 3) {
			gpstate.levels[current_level].active_camera++;
		} else {
			gpstate.levels[current_level].active_camera = 0;
		}
	}
	
	int current_camera = gpstate.levels[current_level].active_camera;

	// camera controls
	if (IsKeyDown(KEY_W) && !gpstate.instruction_poped_up) { gpstate.levels[current_level].camera_angles[current_camera].phi += rotation_speed * dt; }
	if (IsKeyDown(KEY_S) && !gpstate.instruction_poped_up) { gpstate.levels[current_level].camera_angles[current_camera].phi -= rotation_speed * dt; }
	if (IsKeyDown(KEY_A) && !gpstate.instruction_poped_up) { gpstate.levels[current_level].camera_angles[current_camera].theta += rotation_speed * dt; }
	if (IsKeyDown(KEY_D) && !gpstate.instruction_poped_up) { gpstate.levels[current_level].camera_angles[current_camera].theta -= rotation_speed * dt; }
	if (IsKeyDown(KEY_Z) && !gpstate.instruction_poped_up && gpstate.levels[current_level].cameras[current_camera].fovy >= 30.0f) {
		gpstate.levels[current_level].cameras[current_camera].fovy -= zoom_speed * dt;
	}
	if (IsKeyUp(KEY_Z) && gpstate.levels[current_level].cameras[current_camera].fovy <= 45.0f ) {
		gpstate.levels[current_level].cameras[current_camera].fovy += zoom_speed * dt;
	}

	// other controls
	if (IsKeyPressed(KEY_F1)) {
		gpstate.instruction_poped_up = !gpstate.instruction_poped_up;
	}
	
	// camera rotation math
	Vector3 dir;
	dir.x = cosf(gpstate.levels[current_level].camera_angles[current_camera].phi) * sinf(gpstate.levels[current_level].camera_angles[current_camera].theta);
	dir.y = sinf(gpstate.levels[current_level].camera_angles[current_camera].phi);
	dir.z = cosf(gpstate.levels[current_level].camera_angles[current_camera].phi) * cosf(gpstate.levels[current_level].camera_angles[current_camera].theta);
	gpstate.levels[current_level].cameras[current_camera].target = Vector3Add(gpstate.levels[current_level].cameras[current_camera].position, dir);
	
	// side text
	char text[256];
	sprintf(text, "OPERATOR - %s\nCAMERA - %s\nSEE INSTRUCTION BY PRESSING F1", gstate.player_name, gpstate.levels[current_level].camera_names[current_camera]);

	// drawing
	BeginMode3D(gpstate.levels[current_level].cameras[current_camera]);
		rlDisableBackfaceCulling();
		for (int i = 0; i < 10000; i++) {
			draw_object(gpstate.levels[current_level].walls[i]);
		}
		rlEnableBackfaceCulling();
	EndMode3D();
	if (gpstate.instruction_poped_up) {
		instruction_popup();
	}
	DrawText(text, 0, 0, 15.0f, GetColor(0x00E02Fff));
}
