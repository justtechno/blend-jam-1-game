#include <raylib.h>

void draw_lines_rect(Rectangle rect, Color col, float thick) {
	DrawLineEx((Vector2){.x = rect.x, .y = rect.y}, (Vector2){.x = rect.x + rect.width, .y = rect.y}, thick, col);
	DrawLineEx((Vector2){.x = rect.x + rect.width, .y = rect.y}, (Vector2){.x = rect.x + rect.width, .y = rect.y + rect.height}, thick, col);
	DrawLineEx((Vector2){.x = rect.x, .y = rect.y + rect.height}, (Vector2){.x = rect.x + rect.width, .y = rect.y + rect.height}, thick, col);
	DrawLineEx((Vector2){.x = rect.x, .y = rect.y}, (Vector2){.x = rect.x, .y = rect.y + rect.height}, thick, col);
}
