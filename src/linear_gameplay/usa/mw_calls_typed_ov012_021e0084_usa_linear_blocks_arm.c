/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneAnimCallbackPos_021e0084 ov012_021e0084_usa_linear_blocks
#define PlayMotionWithCallback target_0200ee5c_a539956157
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

typedef struct { u32 words[2]; } GameWords2;
extern u8 gMakerCallbacks[];
extern void PlayMotionWithCallback(void *, s32, GameWords2);

/* Entry 42 of the callback table (byte offset 0x150). */
#define ICON_DONE_ENTRY (42 * 8)

/* Gives the item icon callback 42 of the scene's table (adjusted for the
 * control at 0x38) and clears the base's unknown24C5
 * (StartSceneExitAnimation_021e0050 does the opposite). */
void SetSceneAnimCallbackPos_021e0084(MicrogameMaker * scene) {
    u32 value0 = *(u32 *)((((u32)gMakerCallbacks) + ICON_DONE_ENTRY + 4));
    u32 value1 = *(u32 *)((((u32)gMakerCallbacks) + ICON_DONE_ENTRY));
    GameWords2 value2 = (GameWords2){{value1, (value0 - SCENE_CALLBACK_ADJUST)}};
    PlayMotionWithCallback(&scene->icon, 0, value2);
    scene->base.unknown24C5 = 0;
}
