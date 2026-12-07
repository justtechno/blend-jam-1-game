#pragma once
#include <raylib.h>
#include <gameplay/gameplay_objects.h>

typedef struct {
	float phi;
	float theta;
} angle;


typedef struct {
	Camera3D cameras[5];
	char *camera_names[5];
	angle camera_angles[5];
	int active_camera;
	bool camera_movement;
	object walls[1000];
} level;


void gameplay_iterate();
