#pragma once
#include <raylib.h>

typedef struct {
	Texture2D texture;
	Vector2 pos;
	bool is_enemy;
} entity;
