#pragma once
#include <raylib.h>
#include <rlights.h>
void draw_lines_rect(Rectangle rect, Color col, float thick);
// globals
extern float dt;
extern Shader shader_light;
extern Light lights[MAX_LIGHTS];
