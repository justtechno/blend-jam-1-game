#include <raylib.h>
#include <helper.h>

void instruction_popup() {
	int screen_height = GetScreenHeight();
	int screen_width = GetScreenWidth();
	Color popup_color = GetColor(0xffffffff);
	Color border_color = GetColor(0xddddddff);
	Rectangle popup = {
		.x = screen_width / 2 - 250,
		.y = screen_height / 2 - 200,
		.height = 400,
		.width = 500,
	};
	DrawRectangleRec(popup, popup_color);
	draw_lines_rect(popup, border_color, 5.0f);
	char *text = "Operator instruction 1-st edition: \n\n\nCamera control: \n\nMoving camera - press or hold WASD buttons\nSwitching camera - press space\nZooming camera - hold Z button";
	DrawText(text, popup.x + 10, popup.y + 10, 18.0f, BLACK);
}
