/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMicrogameDisplayGame main_02033aa0_usa_SetSceneObjectOrder
#define GetMicrogameObjectSlotOrder target_02031618
#define CountActiveMicrogameObjects target_020313b4
/* NAMES END */
#include "wwdiy/microgame_engine.h"
extern "C" {
int GetMicrogameObjectSlotOrder(u8 *, int), CountActiveMicrogameObjects(u8 *);
}

// Sets the game the display shows and its VRAM target (DISPLAY_TARGET_MAIN
// or DISPLAY_TARGET_SUB), and gives each sprite its draw order: its
// object's place in the game's object order + 1, 0 for objects not in it.
extern "C" void SetMicrogameDisplayGame(MicrogameDisplay *display, u8 *game,
                                    int target) {
  display->game = game;
  display->target = target;
  for (int i = 0; i < MICROGAME_OBJECTS; i++)
    DISPLAY_SHIFTED_SPRITE(DISPLAY_SHIFTED_BASE(display, i))->drawOrder = 0;
  DisplaySprite *sprites = display->sprites;
  for (int i = 0; i < CountActiveMicrogameObjects(game); i++) {
    int object = GetMicrogameObjectSlotOrder(game, i);
    sprites[object].drawOrder = i + 1;
  }
}
