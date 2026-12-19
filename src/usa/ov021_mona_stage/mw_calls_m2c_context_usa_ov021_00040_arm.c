/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_SetDarkness ov021_021ed220_usa_context
#define MonaStage_SetBrightness ov021_021ed250_usa_context
/* NAMES END */
#include "wwdiy/mona_stage.h"

/* Sets how dark the black around the circle of light is, on both screens:
 * `darkness` 6 (as in play) to 16 (all black). `stage` is not used. */
void MonaStage_SetDarkness(MonaStage *stage, int darkness) {
    int picture;

    if (darkness < MONA_DARKNESS_MIN) {
        darkness = MONA_DARKNESS_MIN;
    }
    if (darkness > MONA_DARKNESS_FULL) {
        darkness = MONA_DARKNESS_FULL;
    }
    picture = MONA_DARKNESS_FULL - darkness;
    gStageDisplay.main.blend[STAGE_BLEND_TOP_WEIGHT] = darkness;
    gStageDisplay.main.blend[STAGE_BLEND_BOTTOM_WEIGHT] = picture;
    gStageDisplay.sub.blend[STAGE_BLEND_TOP_WEIGHT] = darkness;
    gStageDisplay.sub.blend[STAGE_BLEND_BOTTOM_WEIGHT] = picture;
}

/* Fades the pictures and sprites of both screens: `brightness` -16 (black)
 * to 0. It replaces the blending MonaStage_SetDarkness uses. `stage` is not
 * used. */
void MonaStage_SetBrightness(MonaStage *stage, int brightness) {
    if (brightness > 0) {
        brightness = 0;
    }
    if (brightness < STAGE_BLACK) {
        brightness = STAGE_BLACK;
    }
    gStageDisplay.main.blendMode = DISPLAY_BLEND_BRIGHTNESS;
    gStageDisplay.main.blend[STAGE_BLEND_TOP_LAYERS] = STAGE_LAYER_BG2 | STAGE_LAYER_OBJ;
    gStageDisplay.main.blend[STAGE_BLEND_BRIGHTNESS] = brightness;
    gStageDisplay.sub.blendMode = DISPLAY_BLEND_BRIGHTNESS;
    gStageDisplay.sub.blend[STAGE_BLEND_TOP_LAYERS] = STAGE_LAYER_BG2 | STAGE_LAYER_OBJ;
    gStageDisplay.sub.blend[STAGE_BLEND_BRIGHTNESS] = brightness;
}
