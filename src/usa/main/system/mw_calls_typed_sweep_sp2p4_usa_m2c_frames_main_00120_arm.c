/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetScreenSettings main_02003b50_usa_m2c_sweep_sp2p4_frame_18
#define G2x_SetBGyAffine_ target_02091324
/* NAMES END */
#include "wwdiy/system.h"

void G2x_SetBGyAffine_();

#define REG_BG2_AFFINE ((void *)0x04000020)
#define REG_BG3_AFFINE ((void *)0x04000030)
#define REG_SUB_BG2_AFFINE ((void *)0x04001020)
#define REG_SUB_BG3_AFFINE ((void *)0x04001030)
#define SCREEN_WIDTH 256
#define SCREEN_HEIGHT 192
#define ALL_LAYERS 0x1F            /* BG0-BG3 and OBJ */
#define BRIGHTNESS_BLACK (-16)

/* Puts the display settings (gScreens) in their start state: both screens
 * black, all layers visible, BG mode 0 with BG0-BG3 in screen blocks 0, 2, 4
 * and 6 and character blocks 1, 1, 1 and 5, priorities 2, 0, 0 and 1,
 * identity matrices, no scroll, window, blend or pending fill. The affine BG
 * registers are set at once, the rest waits for ApplyDisplaySettings. */
void ResetScreenSettings(DisplaySettings *settings) {
    int identity[4];

    identity[0] = FX_ONE;
    identity[3] = FX_ONE;
    identity[1] = 0;
    identity[2] = 0;
    G2x_SetBGyAffine_(REG_BG2_AFFINE, identity, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
    G2x_SetBGyAffine_(REG_BG3_AFFINE, identity, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
    G2x_SetBGyAffine_(REG_SUB_BG2_AFFINE, identity, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);
    G2x_SetBGyAffine_(REG_SUB_BG3_AFFINE, identity, SCREEN_WIDTH, SCREEN_HEIGHT, 0, 0);

    settings->displayMode = 1;
    settings->bgMode = 0;
    settings->bg0Mode = 0;

    settings->main.brightness = BRIGHTNESS_BLACK;
    settings->main.layers = ALL_LAYERS;
    settings->main.bg01[0].screenSize = 0;
    settings->main.bg01[0].colorMode = 0;
    settings->main.bg01[0].screenBase = 0;
    settings->main.bg01[0].charBase = 1;
    settings->main.bg01[1].screenSize = 0;
    settings->main.bg01[1].colorMode = 0;
    settings->main.bg01[1].screenBase = 2;
    settings->main.bg01[1].charBase = 1;
    settings->main.bg2.textSize = 0;
    settings->main.bg2.affineSize = 1;
    settings->main.bg2.extendedSize = 1;
    settings->main.bg2.colorMode = 0;
    settings->main.bg2.screenBase = 4;
    settings->main.bg2.charBase = 1;
    settings->main.bg3.textSize = 0;
    settings->main.bg3.affineSize = 1;
    settings->main.bg3.extendedSize = 1;
    settings->main.bg3.colorMode = 0;
    settings->main.bg3.screenBase = 6;
    settings->main.bg3.charBase = 5;
    settings->main.priority[0] = 2;
    settings->main.priority[1] = 0;
    settings->main.priority[2] = 0;
    settings->main.priority[3] = 1;
    settings->main.affine[0].matrix[0] = FX_ONE;
    settings->main.affine[0].matrix[1] = 0;
    settings->main.affine[0].matrix[2] = 0;
    settings->main.affine[0].matrix[3] = FX_ONE;
    settings->main.affine[0].centerX = SCREEN_WIDTH;
    settings->main.affine[0].centerY = SCREEN_HEIGHT;
    settings->main.affine[0].x = 0;
    settings->main.affine[0].y = 0;
    settings->main.affine[1].matrix[0] = FX_ONE;
    settings->main.affine[1].matrix[1] = 0;
    settings->main.affine[1].matrix[2] = 0;
    settings->main.affine[1].matrix[3] = FX_ONE;
    settings->main.affine[1].centerX = SCREEN_WIDTH;
    settings->main.affine[1].centerY = SCREEN_HEIGHT;
    settings->main.affine[1].x = 0;
    settings->main.affine[1].y = 0;
    settings->main.scroll[0][0] = 0;
    settings->main.scroll[0][1] = 0;
    settings->main.scroll[1][0] = 0;
    settings->main.scroll[1][1] = 0;
    settings->main.scroll[2][0] = 0;
    settings->main.scroll[2][1] = 0;
    settings->main.scroll[3][0] = 0;
    settings->main.scroll[3][1] = 0;
    settings->main.windows[0][0] = 0;
    settings->main.windows[0][1] = 0;
    settings->main.windows[0][2] = 0;
    settings->main.windows[0][3] = 0;
    settings->main.windows[1][0] = 0;
    settings->main.windows[1][1] = 0;
    settings->main.windows[1][2] = 0;
    settings->main.windows[1][3] = 0;
    settings->main.planes[DISPLAY_WINDOW0].layers = ALL_LAYERS;
    settings->main.planes[DISPLAY_WINDOW0].effect = 0;
    settings->main.planes[DISPLAY_WINDOW1].layers = ALL_LAYERS;
    settings->main.planes[DISPLAY_WINDOW1].effect = 0;
    settings->main.planes[DISPLAY_OBJ_WINDOW].layers = ALL_LAYERS;
    settings->main.planes[DISPLAY_OBJ_WINDOW].effect = 0;
    settings->main.planes[DISPLAY_OUTSIDE].layers = ALL_LAYERS;
    settings->main.planes[DISPLAY_OUTSIDE].effect = 0;
    settings->main.windowEnable = 0;
    settings->main.blendMode = DISPLAY_BLEND_NONE;
    settings->main.blend[0] = ALL_LAYERS;
    settings->main.blend[1] = ALL_LAYERS;
    settings->main.blend[2] = 0;
    settings->main.blend[3] = 0;
    settings->main.blend[4] = 0;

    settings->subBgMode = 0;
    settings->sub.brightness = BRIGHTNESS_BLACK;
    settings->sub.layers = ALL_LAYERS;
    settings->sub.bg01[0].screenSize = 0;
    settings->sub.bg01[0].colorMode = 0;
    settings->sub.bg01[0].screenBase = 0;
    settings->sub.bg01[0].charBase = 1;
    settings->sub.bg01[1].screenSize = 0;
    settings->sub.bg01[1].colorMode = 0;
    settings->sub.bg01[1].screenBase = 2;
    settings->sub.bg01[1].charBase = 1;
    settings->sub.bg2.textSize = 0;
    settings->sub.bg2.affineSize = 1;
    settings->sub.bg2.extendedSize = 1;
    settings->sub.bg2.colorMode = 0;
    settings->sub.bg2.screenBase = 4;
    settings->sub.bg2.charBase = 1;
    settings->sub.bg3.textSize = 0;
    settings->sub.bg3.affineSize = 1;
    settings->sub.bg3.extendedSize = 1;
    settings->sub.bg3.colorMode = 0;
    settings->sub.bg3.screenBase = 6;
    settings->sub.bg3.charBase = 5;
    settings->sub.priority[0] = 2;
    settings->sub.priority[1] = 0;
    settings->sub.priority[2] = 0;
    settings->sub.priority[3] = 1;
    settings->sub.affine[0].matrix[0] = FX_ONE;
    settings->sub.affine[0].matrix[1] = 0;
    settings->sub.affine[0].matrix[2] = 0;
    settings->sub.affine[0].matrix[3] = FX_ONE;
    settings->sub.affine[0].centerX = SCREEN_WIDTH;
    settings->sub.affine[0].centerY = SCREEN_HEIGHT;
    settings->sub.affine[0].x = 0;
    settings->sub.affine[0].y = 0;
    settings->sub.affine[1].matrix[0] = FX_ONE;
    settings->sub.affine[1].matrix[1] = 0;
    settings->sub.affine[1].matrix[2] = 0;
    settings->sub.affine[1].matrix[3] = FX_ONE;
    settings->sub.affine[1].centerX = SCREEN_WIDTH;
    settings->sub.affine[1].centerY = SCREEN_HEIGHT;
    /* The retail code clears the main screen's BG3 position again here; the
     * sub screen's (sub.affine[1].x and y) is never set. */
    settings->main.affine[1].x = 0;
    settings->main.affine[1].y = 0;
    settings->sub.scroll[0][0] = 0;
    settings->sub.scroll[0][1] = 0;
    settings->sub.scroll[1][0] = 0;
    settings->sub.scroll[1][1] = 0;
    settings->sub.scroll[2][0] = 0;
    settings->sub.scroll[2][1] = 0;
    settings->sub.scroll[3][0] = 0;
    settings->sub.scroll[3][1] = 0;
    settings->sub.windows[0][0] = 1;
    settings->sub.windows[0][1] = 1;
    settings->sub.windows[0][2] = 0;
    settings->sub.windows[0][3] = 0;
    settings->sub.windows[1][0] = 1;
    settings->sub.windows[1][1] = 1;
    settings->sub.windows[1][2] = 0;
    settings->sub.windows[1][3] = 0;
    settings->sub.planes[DISPLAY_WINDOW0].layers = ALL_LAYERS;
    settings->sub.planes[DISPLAY_WINDOW0].effect = 0;
    settings->sub.planes[DISPLAY_WINDOW1].layers = ALL_LAYERS;
    settings->sub.planes[DISPLAY_WINDOW1].effect = 0;
    settings->sub.planes[DISPLAY_OBJ_WINDOW].layers = ALL_LAYERS;
    settings->sub.planes[DISPLAY_OBJ_WINDOW].effect = 0;
    settings->sub.planes[DISPLAY_OUTSIDE].layers = ALL_LAYERS;
    settings->sub.planes[DISPLAY_OUTSIDE].effect = 0;
    settings->sub.windowEnable = 0;
    settings->sub.blendMode = DISPLAY_BLEND_NONE;
    settings->sub.blend[0] = ALL_LAYERS;
    settings->sub.blend[1] = ALL_LAYERS;
    settings->sub.blend[2] = 0;
    settings->sub.blend[3] = 0;
    settings->sub.blend[4] = 0;

    settings->fill.pending = 0;
    settings->fill.halfwords = 0;
    settings->fill.dest = 0;
    settings->fill.value = 0;
    settings->fill.size = 0;
}
