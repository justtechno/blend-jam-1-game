#pragma once
#include <raylib.h>

typedef struct {
	Model model;
	Vector3 pos;
	Color col;
} object;
BoundingBox get_object_hitbox(object obj);
void draw_object(object obj);
object init_object(Model m, Vector3 pos, Color tint);
