#include "raylib.h"

#include "controller.h"
#include "gfx.h"

enum {
	NES_SCREEN_WIDTH = 256,
	NES_SCREEN_HEIGHT = 240
};

static struct display {
	RenderTexture2D viewport;
	int scale;
} display;

static inline Rectangle pack_src(int width, int height)
{
	return (Rectangle){
		.x = 0,
		.y = 0,
		.width = (float)width,
		.height = (float)height
	};
}

static inline Rectangle pack_dest(int scale)
{
	return (Rectangle){
		.x = 0,
		.y = 0,
		.width = (float)(NES_SCREEN_WIDTH * scale),
		.height = (float)(NES_SCREEN_HEIGHT * scale)
	};
}

void
gfx_destroy(void)
{
	CloseWindow();
}

void
gfx_draw_frame(const uint32_t *frame_buf)
{
	BeginTextureMode(display.viewport);
		ClearBackground(BLACK);
		UpdateTexture(display.viewport.texture, frame_buf);
	EndTextureMode();

	BeginDrawing();
		DrawTexturePro(
			display.viewport.texture,
			pack_src(display.viewport.texture.width, display.viewport.texture.height),
			pack_dest(display.scale),
			(Vector2){ 0, 0 },
			0.0f,
			WHITE
		);
	EndDrawing();
}

void
gfx_init(int scale)
{
	SetTraceLogLevel(LOG_NONE);

	InitWindow(NES_SCREEN_WIDTH * scale, NES_SCREEN_HEIGHT * scale, "");
	SetTargetFPS(60);

	display.scale = scale;
	display.viewport = LoadRenderTexture(NES_SCREEN_WIDTH, NES_SCREEN_HEIGHT);
	SetTextureFilter(display.viewport.texture, TEXTURE_FILTER_POINT);
}

int
gfx_should_exit(void)
{
	return WindowShouldClose();
}

void
gfx_poll_controller(uint8_t *reg)
{
	*reg = 0;

	if (IsKeyDown(KEY_Z))     *reg |= BUTTON_A;
	if (IsKeyDown(KEY_X))     *reg |= BUTTON_B;
	if (IsKeyDown(KEY_A))     *reg |= BUTTON_SELECT;
	if (IsKeyDown(KEY_S))     *reg |= BUTTON_START;
	if (IsKeyDown(KEY_UP))    *reg |= BUTTON_UP;
	if (IsKeyDown(KEY_DOWN))  *reg |= BUTTON_DOWN;
	if (IsKeyDown(KEY_LEFT))  *reg |= BUTTON_LEFT;
	if (IsKeyDown(KEY_RIGHT)) *reg |= BUTTON_RIGHT;
}

void
gfx_set_target_fps(int fps)
{
	SetTargetFPS(fps);
}
