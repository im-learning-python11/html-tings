#include <3ds.h>
#include <citro2d.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

#define SCREEN_W 400
#define SCREEN_H 240
#define MAP_W 8
#define MAP_H 8

static const char world[MAP_H][MAP_W + 1] = {
    "########",
    "#......#",
    "#.##...#",
    "#......#",
    "#...##.#",
    "#......#",
    "#......#",
    "########"
};

static C2D_TextBuf textBuf;
static C2D_Text hudText;
static C2D_Text lowerText;
static float playerX = 1.5f;
static float playerY = 1.5f;
static float heading = 0.0f;
static unsigned int interactCount = 0;
static bool showMessage = false;

static bool isWall(float x, float y) {
    int mx = (int)x;
    int my = (int)y;
    if (mx < 0 || my < 0 || mx >= MAP_W || my >= MAP_H) return true;
    return world[my][mx] == '#';
}

static void drawRect(float x, float y, float w, float h, u32 color) {
    C2D_DrawRectSolid(x, y, w, h, 0.0f, color);
}

static void drawText(const char *value, float x, float y, float scale, u32 color) {
    C2D_Text text;
    C2D_TextParse(&text, textBuf, value);
    C2D_TextOptimize(&text);
    C2D_DrawText(&text, C2D_WithColor, x, y, 0.5f, scale, scale, color);
}

static void renderWorld(void) {
    drawRect(0, 0, SCREEN_W, 120, C2D_Color32(25, 34, 43, 255));
    drawRect(0, 120, SCREEN_W, 120, C2D_Color32(49, 43, 35, 255));

    /* Layered perspective gives us a cheap first-person scene while the
       phone game's actual model and texture formats are being researched. */
    const float inset[] = {0, 25, 55, 88, 120, 147, 169};
    const u8 shade[] = {82, 74, 65, 55, 44, 35, 26};
    for (int i = 6; i >= 0; --i) {
        float x = inset[i];
        float y = 22.0f + inset[i] * 0.42f;
        float w = SCREEN_W - 2.0f * x;
        float h = SCREEN_H - 2.0f * y;
        u8 s = shade[i];
        drawRect(x, y, w, h, C2D_Color32(s, s - 5, s - 12, 255));
    }

    /* Doorway at the end of the corridor. */
    drawRect(165, 73, 70, 104, C2D_Color32(18, 24, 27, 255));
    drawRect(173, 80, 54, 97, C2D_Color32(39, 57, 59, 255));
    drawRect(195, 80, 3, 97, C2D_Color32(103, 111, 94, 255));

    /* Crosshair. */
    drawRect(197, 117, 6, 2, C2D_Color32(220, 206, 164, 220));
    drawRect(199, 115, 2, 6, C2D_Color32(220, 206, 164, 220));

    drawRect(8, 8, 132, 24, C2D_Color32(5, 8, 10, 180));
    drawText("RAPTURE // ENTRY HALL", 14, 12, 0.48f, C2D_Color32(221, 205, 164, 255));
    drawRect(8, 207, 170, 25, C2D_Color32(5, 8, 10, 190));
    drawText(showMessage ? "INTERACTION REGISTERED" : "A  INTERACT", 14, 213, 0.48f,
             C2D_Color32(226, 218, 194, 255));
}

static void renderLower(void) {
    C2D_TargetClear(C2D_GetScreenTarget(GFX_BOTTOM, GFX_LEFT), C2D_Color32(13, 18, 21, 255));
    C2D_SceneBegin(C2D_GetScreenTarget(GFX_BOTTOM, GFX_LEFT));

    drawRect(0, 0, 320, 34, C2D_Color32(31, 42, 45, 255));
    drawText("RAPTURE // STATUS", 12, 10, 0.58f, C2D_Color32(221, 205, 164, 255));

    drawRect(12, 51, 296, 56, C2D_Color32(30, 39, 41, 255));
    drawText("VITALS", 22, 60, 0.48f, C2D_Color32(200, 190, 163, 255));
    drawRect(22, 82, 160, 9, C2D_Color32(77, 27, 24, 255));
    drawRect(22, 82, 160, 9, C2D_Color32(154, 58, 43, 255));

    drawRect(12, 118, 296, 54, C2D_Color32(30, 39, 41, 255));
    drawText("EVE", 22, 127, 0.48f, C2D_Color32(200, 190, 163, 255));
    drawRect(22, 149, 160, 9, C2D_Color32(22, 54, 75, 255));
    drawRect(22, 149, 112, 9, C2D_Color32(55, 125, 155, 255));

    drawRect(12, 184, 296, 44, C2D_Color32(31, 42, 45, 255));
    drawText("TOUCH PANEL  //  MENU", 22, 198, 0.48f, C2D_Color32(221, 205, 164, 255));
    drawText("2DS WEDGE CONTROLS", 22, 216, 0.42f, C2D_Color32(154, 164, 158, 255));
}

int main(int argc, char **argv) {
    gfxInitDefault();
    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
    C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
    C2D_Prepare();
    textBuf = C2D_TextBufNew(4096);

    C3D_RenderTarget *top = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
    C3D_RenderTarget *bottom = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);

    hidSetRepeatParameters(20, 5);

    while (aptMainLoop()) {
        hidScanInput();
        u32 down = hidKeysDown();
        u32 held = hidKeysHeld();

        circlePosition pad;
        hidCircleRead(&pad);
        float forward = -(float)pad.dy / 156.0f * 0.055f;
        float strafe = (float)pad.dx / 156.0f * 0.035f;
        float nx = playerX + sinf(heading) * forward + cosf(heading) * strafe;
        float ny = playerY + cosf(heading) * forward - sinf(heading) * strafe;
        if (!isWall(nx, playerY)) playerX = nx;
        if (!isWall(playerX, ny)) playerY = ny;

        if (held & KEY_DLEFT) heading -= 0.035f;
        if (held & KEY_DRIGHT) heading += 0.035f;
        if (down & KEY_A) {
            ++interactCount;
            showMessage = true;
        }
        if (down & KEY_B) showMessage = false;

        touchPosition touch;
        hidTouchRead(&touch);
        if (down & KEY_TOUCH) {
            if (touch.py > 184) showMessage = !showMessage;
        }

        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
        C2D_TargetClear(top, C2D_Color32(8, 12, 15, 255));
        C2D_SceneBegin(top);
        renderWorld();

        C2D_TargetClear(bottom, C2D_Color32(13, 18, 21, 255));
        C2D_SceneBegin(bottom);
        renderLower();

        C3D_FrameEnd(0);
        C2D_TextBufClear(textBuf);
    }

    C2D_TextBufDelete(textBuf);
    C2D_Fini();
    C3D_Fini();
    gfxExit();
    return 0;
}
