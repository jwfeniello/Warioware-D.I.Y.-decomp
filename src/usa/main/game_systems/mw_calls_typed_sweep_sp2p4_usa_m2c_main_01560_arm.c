/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMicrogameDisplayObject main_02033b4c_usa_m2c_sweep_sp2p4_byte
#define LoadMicrogameDisplayBackground main_0203416c_usa_m2c_sweep_sp2p4_byte
#define WritePackedTileRegion target_01ff8bc4
#define SetDisplaySpriteFrame target_02032f98
/* NAMES END */
#include "wwdiy/microgame_engine.h"

void WritePackedTileRegion();
void SetDisplaySpriteFrame();

/* Display slot 10: shows frame `frame` of an object's art at (x, y) of the
 * play area; art -1 hides it. */
void DrawMicrogameDisplayObject(MicrogameDisplay *display, int object, int art, int frame, short x, short y,
                                u8 switchOn) {
    u8 *game;
    int offset;
    u8 *base;

    game = display->game;
    if (game == 0) {
        return;
    }
    offset = object * DISPLAY_SPRITE_SIZE;
    SetDisplaySpriteFrame((u8 *)display->sprites + offset, game, object, art, frame);
    base = (u8 *)display + offset;         /* DISPLAY_SHIFTED_BASE */
    DISPLAY_SHIFTED_SPRITE(base)->target = display->target;
    DISPLAY_SHIFTED_SPRITE(base)->x = x + DISPLAY_SCREEN_OFFSET;
    DISPLAY_SHIFTED_SPRITE(base)->y = y + DISPLAY_SCREEN_OFFSET;
    DISPLAY_SHIFTED_SPRITE(base)->switchOn = switchOn;
    DISPLAY_SHIFTED_SPRITE(base)->flipX = display->flipX;
    DISPLAY_SHIFTED_SPRITE(base)->flipY = display->flipY;
}

/* Older version, not used by the build (the current one is in
 * mw_calls_typed_main_usa_780_1_arm.c): unpacks the game's background into
 * the display's canvas. */
void LoadMicrogameDisplayBackground(MicrogameDisplay *display) {
    u8 *game;

    game = display->game;
    if (game == 0) {
        return;
    }
    WritePackedTileRegion(&display->background, game + GAME_BACKGROUND);
}
