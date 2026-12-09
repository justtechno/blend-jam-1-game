#include <raylib.h>
#define RAYGUI_IMPLEMENTATION
#include <raygui.h>
#include <raymath.h>
#include <helper.h>
#include <game_state.h>
#include <mainmenu.h>
#include <stdio.h>
#include <stdlib.h>
#include <gameplay/gameplay_state.h>
#include <gameplay/gameplay_objects.h>

mainmenu_state mstate = {
	.edit_mode = true,
	.deny_count = 0,
};
float generic_button_width = 150;
float generic_button_height = 50;

char *deny_phrases[] = {
	"Okay, we have a cookies!",
	"Seriously? \nWe will offer you lots of money.",
	"Cats are appearing...",
	"Please!!!",
	"What do you need, just say, \nwe are ready to give you anything.",
	"We need you!!!",
	"We can give you and your cats \ntons of catnip for free \nif you help.",
	"Okay, just... Remember our offer",
	"Think twice before denying",
	"*cats meow sounds*",
	"*cats meow sounds* help"
};
constexpr int deny_count = sizeof(deny_phrases) / sizeof(deny_phrases[0]);

void deny_popup() {
	int screen_height = GetScreenHeight();
	int screen_width = GetScreenWidth();
	Color popup_color = GetColor(0xFBFBFBff);
	Color border_color = GetColor(0x305BABff);
	Rectangle popup = {
		.x = screen_width / 2 - 250,
		.y = screen_height / 2 - 200,
		.height = 400,
		.width = 500,
	};
	DrawRectangleRec(popup, popup_color);
	draw_lines_rect(popup, border_color, 5.0f);
	if (mstate.deny_count <= deny_count) {
		DrawText(deny_phrases[mstate.deny_count - 1], popup.x + 10, popup.y + popup.height / 2, 20.0f, BLACK);
	} else {
		mstate.deny_count = 1;
		DrawText(deny_phrases[mstate.deny_count - 1], popup.x + 10, popup.y + popup.height / 2, 20.0f, BLACK);
	}
	
	Rectangle close_button = {
		.x = popup.x + 10,
		.y = popup.y + 10,
		.height = 20,
		.width = 20,
	};
	if (GuiButton(close_button, GuiIconText(ICON_CROSS, nullptr))) {
		mstate.poped_up = false;
	}
}

void draw_mainmenu() {
	// variables
	int screen_height = GetScreenHeight();
	int screen_width = GetScreenWidth();
	

	// employment letter itself
	Rectangle paper = {
		.x = screen_width / 2 - 300,
		.y = screen_height / 2 - 250,
		.height = 500,
		.width = 600,
	};
	Color paper_color = GetColor(0xFAFAFAff);
	Color border_color = GetColor(0x305BABff);
	DrawRectangleRec(paper, paper_color);
	draw_lines_rect(paper, border_color, 5.0f);

	// text
	char *text = "You have been recommended to me by your previous employers \n at Camera Security Corp., and I deseparately need \n your assistance. I have stumbled upon an amazing \ndiscovery for all of catkind, and I need to protect it at all costs. \n\n\n If you humbly accept this employment, please sign below. I \n hardly expect trouble, but you never know...";
	DrawText(text, paper.x + 10, paper.y + 100, 18.0f, BLACK);

	// name input
	GuiSetStyle(TEXTBOX, BASE_COLOR_NORMAL, 0);
	GuiSetStyle(TEXTBOX, BASE_COLOR_FOCUSED, 0);
	GuiSetStyle(TEXTBOX, BASE_COLOR_PRESSED, 0);
	GuiSetStyle(TEXTBOX, BASE_COLOR_DISABLED, 0);
	GuiSetStyle(TEXTBOX, BORDER_COLOR_NORMAL, 0);	
	GuiSetStyle(TEXTBOX, BORDER_COLOR_FOCUSED, 0);
	GuiSetStyle(TEXTBOX, BORDER_COLOR_PRESSED, 0);
	GuiSetStyle(TEXTBOX, BORDER_COLOR_DISABLED, 0);
	GuiSetStyle(DEFAULT, TEXT_SIZE, 20);
	GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, ColorToInt(border_color));
	GuiSetStyle(DEFAULT, TEXT_COLOR_FOCUSED, ColorToInt(border_color));
	GuiSetStyle(DEFAULT, TEXT_COLOR_PRESSED, ColorToInt(border_color));
	GuiSetStyle(DEFAULT, TEXT_COLOR_DISABLED, ColorToInt(border_color));

	DrawText("Dear ", paper.x + 35, paper.y + 10, 25.0f, border_color);
	Rectangle input = {.x = paper.x + 30 + MeasureText("Dear ", 25.0f), .y = paper.y + 10, .width = 400, .height = 20};
	DrawLine(input.x, input.y + 20, input.x + input.width, input.y + 20, border_color);
	if (GuiTextBox(input, gstate.player_name, 64, mstate.edit_mode)) {
		mstate.edit_mode = !mstate.edit_mode;
	}

	// buttons
	Rectangle credits_rect = {
		.x = paper.x + 10,
		.y = paper.y + paper.height - 90,
		.height = generic_button_height,
		.width = generic_button_width,
	};
	Rectangle play_rect = {
		.x = paper.x + paper.width - 170,
		.y = paper.y + paper.height - 90,
		.height = generic_button_height,
		.width = generic_button_width,
	};
	Rectangle nah_rect = {
		.x = paper.x + paper.width - 170,
		.y = paper.y + paper.height - 170,
		.height = generic_button_height,
		.width = generic_button_width,
	};

	GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0x000000ff);
	GuiSetStyle(DEFAULT, TEXT_COLOR_FOCUSED, 0x000000ff);
	GuiSetStyle(DEFAULT, TEXT_COLOR_PRESSED, 0x000000ff);
	GuiSetStyle(DEFAULT, TEXT_COLOR_DISABLED, 0x000000ff);
	GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, 0xffffffff);
	GuiSetStyle(BUTTON, BASE_COLOR_PRESSED, 0xffffffff);
	GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, 0xffffffff);
	GuiSetStyle(BUTTON, BORDER_COLOR_NORMAL, 0x000000ff);
	GuiSetStyle(BUTTON, BORDER_COLOR_PRESSED, 0x000000ff);
	GuiSetStyle(BUTTON, BORDER_COLOR_FOCUSED, 0x000000ff);
	if (GuiButton(credits_rect, "Game credits") && !mstate.poped_up) {
		
	}

	GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0xffffffff);
	GuiSetStyle(DEFAULT, TEXT_COLOR_FOCUSED, 0xffffffff);
	GuiSetStyle(DEFAULT, TEXT_COLOR_PRESSED, 0xffffffff);
	GuiSetStyle(DEFAULT, TEXT_COLOR_DISABLED, 0xffffffff);
	GuiSetStyle(BUTTON, BORDER_COLOR_NORMAL, 0);
	GuiSetStyle(BUTTON, BORDER_COLOR_PRESSED, 0);
	GuiSetStyle(BUTTON, BORDER_COLOR_FOCUSED, 0);
	GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, 0x2DC75Cff);
	GuiSetStyle(BUTTON, BASE_COLOR_PRESSED, 0x259949ff);
	GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, 0x259949ff);
	if (GuiButton(play_rect, "Sign me up!") && !mstate.poped_up) {
		object newarr[] = {
			(object){
				.model = LoadModelFromMesh(GenMeshPlane(10000, 10000, 1, 1)),
				.pos = {0, 0, 0},
				.col = GRAY,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(500, 100, 1)),
				.pos = {300, 50, 500},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(500, 100, 1)),
				.pos = {-300, 50, 500},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(100, 10, 1)),
				.pos = {0, 95.0f, 500},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(500, 100, 1)),
				.pos = {300, 50, -500},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(500, 100, 1)),
				.pos = {-300, 50, -500},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(100, 10, 1)),
				.pos = {0, 95.0f, -500},
				.col = WHITE,
			},	
			(object){
				.model = LoadModelFromMesh(GenMeshCube(1, 100, 500)),
				.pos = {500, 50, -300},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(1, 100, 500)),
				.pos = {500, 50, 300},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(1, 10, 100)),
				.pos = {500, 95.0f, 0},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(1, 100, 1000)),
				.pos = {-500, 50, 0},
				.col = WHITE,
			},	
			(object){
				.model = LoadModelFromMesh(GenMeshCube(1, 100, 500)),
				.pos = {75, 50, 750},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(1, 100, 500)),
				.pos = {-75, 50, 750},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(1, 100, 500)),
				.pos = {75, 50, -750},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(1, 100, 500)),
				.pos = {-75, 50, 1250},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(1, 100, 500)),
				.pos = {75, 50, 1250},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(1, 100, 500)),
				.pos = {-75, 50, 1750},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(1, 100, 500)),
				.pos = {75, 50, 1750},
				.col = WHITE,
			},
			// end of hallway 2
			(object){
				.model = LoadModelFromMesh(GenMeshCube(150, 100, 1)),
				.pos = {0, 50, 2000},
				.col = WHITE,
			},
			// hallway 1
			(object){
				.model = LoadModelFromMesh(GenMeshCube(1, 100, 500)),
				.pos = {-75, 50, -750},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(500, 100, 1)),
				.pos = {750, 50, -75},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(500, 100, 1)),
				.pos = {1250, 50, -75},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(500, 100, 1)),
				.pos = {1250, 50, 75},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(500, 100, 1)),
				.pos = {1750, 50, -75},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(500, 100, 1)),
				.pos = {1750, 50, 75},
				.col = WHITE,
			},
			// end of hallway 1
			(object){
				.model = LoadModelFromMesh(GenMeshCube(1, 100, 150)),
				.pos = {2000, 50, 0},
				.col = WHITE,
			},
			// hallway 3
			(object){
				.model = LoadModelFromMesh(GenMeshCube(500, 100, 1)),
				.pos = {750, 50, 75},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(1, 100, 500)),
				.pos = {-75, 50, -750},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(1, 100, 500)),
				.pos = {-75, 50, -1250},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(1, 100, 500)),
				.pos = {75, 50, -1250},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(1, 100, 500)),
				.pos = {-75, 50, -1750},
				.col = WHITE,
			},
			(object){
				.model = LoadModelFromMesh(GenMeshCube(1, 100, 500)),
				.pos = {75, 50, -1750},
				.col = WHITE,
			},
			// end of hallway
			(object){
				.model = LoadModelFromMesh(GenMeshCube(150, 100, 1)),
				.pos = {0, 50, -2000},
				.col = WHITE,
			},
			// roof
			(object){
				.model = LoadModelFromMesh(GenMeshCube(10000, 10, 10000)),
				.pos = { 0.0f, 100.0f, 0.0f },
				.col = GRAY,
			},
		};
		int wallcount = sizeof(newarr) / sizeof(newarr[0]);
		for (int i = 0; i < wallcount; i++) {
			newarr[i].model.materials[0].shader = shader_light;
		}
		memcpy(gpstate.levels[0].walls, newarr, sizeof(newarr));
		gstate.current_scene = SCENE_GAME;
	}

	GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, 0xBD0A0Aff);
	GuiSetStyle(BUTTON, BASE_COLOR_PRESSED, 0x8A0808ff);
	GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, 0x8A0808ff);
	if (GuiButton(nah_rect, "Nah") && !mstate.poped_up) {
		mstate.deny_count++;
		mstate.poped_up = true;
	}

	// cross decoration
	Rectangle close_button = {
		.x = paper.x + 10,
		.y = paper.y + 10,
		.height = 20,
		.width = 20,
	};
	if (GuiButton(close_button, GuiIconText(ICON_CROSS, nullptr)) && !mstate.poped_up) {	
		mstate.deny_count++;
		mstate.poped_up = true;
	}
	

	// drawing popup if needed
	if (mstate.poped_up) {
		deny_popup();
		mstate.edit_mode = false;
	}
}
