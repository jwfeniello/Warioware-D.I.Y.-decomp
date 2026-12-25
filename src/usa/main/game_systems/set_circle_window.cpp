#include "wwdiy/scene.h"

extern "C" {
void FillTilemapRange(BgLayer *layer, int tile);
void ClampInt_02038110(int *value, int low, int high);
void DrawTiledWindow(BgLayer *layer, int x, int y, int width, int height, void *tiles);
}

#pragma always_inline on
static inline int Max(int a, int b) { return a >= b ? a : b; }

/* Clears the layer and draws the bare prompt window, unless it is empty. */
static inline void DrawPromptWindow(BgLayer *layer, int x, int y, int width, int height, void *tiles) {
    FillTilemapRange(layer, 0);
    if (width != 0 && height != 0)
        DrawTiledWindow(layer, x, y, width, height, tiles);
}

/* One frame of a prompt window that grows or shrinks around its centre:
 * clears the tilemap and draws the window `size` tiles to each side of the
 * centre, at most the whole rectangle (in tiles). If the scene darkens
 * behind its prompts, the hardware window follows (its border tiles stay
 * dark) and everything outside it gets darker, down to brightness -8.
 * Returns 1 once the window has its full size. A negative size only clears. */
extern "C" int SetCircleWindow(SceneBase *scene, int size, int left, int top, int width, int height,
                               BgLayer *layer, void *tiles) {
    int fullSize = Max(width, height) / 2;
    if (size < 0) {
        FillTilemapRange(layer, 0);
        return 0;
    }
    int centerX = left + width / 2;
    int centerY = top + height / 2;
    int x = centerX - size;
    int y = centerY - size;
    int w = size * 2;
    int h = size * 2;
    ClampInt_02038110(&x, left, centerX);
    ClampInt_02038110(&y, top, centerY);
    ClampInt_02038110(&w, 0, width);
    ClampInt_02038110(&h, 0, height);
    if (scene->darkenBehindPrompt) {
        int brightness = -size;
        if (brightness < -8)
            brightness = -8;
        gScreens[SCREEN_MAIN].windows[0][0] = x * 8 + 8;
        gScreens[SCREEN_MAIN].windows[0][1] = y * 8 + 8;
        gScreens[SCREEN_MAIN].windows[0][2] = (x + w) * 8 - 8;
        gScreens[SCREEN_MAIN].windows[0][3] = (y + h) * 8 - 8;
        gScreens[SCREEN_MAIN].windowInside = 0x1F;   /* all layers, no effect */
        gScreens[SCREEN_MAIN].windowInsideEffect = 0;
        gScreens[SCREEN_MAIN].windowOutside = 0x1F;
        gScreens[SCREEN_MAIN].windowOutsideEffect = 1;
        gScreens[SCREEN_MAIN].windowEnable = 7;
        gScreens[SCREEN_MAIN].blend[0] = 2;       /* darken ... */
        gScreens[SCREEN_MAIN].blend[1] = 0x3D;    /* ... all but BG1, the window itself */
        gScreens[SCREEN_SUB].previousBrightness = brightness;
    }
    DrawPromptWindow(layer, x, y, w, h, tiles);
    return size == fullSize;
}
