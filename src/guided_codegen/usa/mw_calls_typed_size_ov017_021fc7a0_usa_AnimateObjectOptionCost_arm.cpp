/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateObjectSizeCost ov017_021fc7a0_usa_AnimateObjectOptionCost
#define DrawNumberAlt target_02037ad4
#define gNoCallback target_020bfc00
#define gGraphicsMenuAnimation target_021a2ba0
#define gSaveManagerHigh target_021cad24
#define gBgLayers target_021a0ad0
#define SquarePlusOne16 target_02031868
#define GetFreeObjectTileCount target_0203135c
#define PlaySoundEffect target_02005ba4
#define SetAnimationCallback target_0200ee5c
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern int gGraphicsMenuAnimation; /* animation chosen on the object screen */
extern GraphicsAppState gSaveManagerHigh;
extern u8 gBgLayers[]; /* the tilemap DrawNumberAlt writes into */
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
/* (n + 1) squared: the 16x16 cells of one frame of an object of size n. */
int SquarePlusOne16(int);
int GetFreeObjectTileCount(u8 *);
void PlaySoundEffect(GraphicsSound *, int), DrawNumberAlt(u8 *, int, int, int, int, int),
    SetAnimationCallback(void *, int, MemberCallbackRecord),
    SetAnimationActive(GraphicsWidget *, int), RestartControlAnimation(void *, int);
}

#define CALLBACK_OPEN_ANIMATION_NAME 28 /* OpenObjectNameEditor */
#define SOUND_COUNT 39
#define COST_END_DELAY 30               /* frames shown after the count */

/* Per-frame callback after the object size was confirmed (table entry
 * 65): counts the tiles of the new object's first frame off the free
 * tiles, one per frame (the control timer, 4.12 fixed point), with sound
 * 39 on every other one. 30 frames after the count it clears itself,
 * chooses animation 0, clears controlC84's callback, turns on the name
 * editor's buttons[1] and starts the scene's control animation, which
 * ends in OpenObjectNameEditor. */
extern "C" void AnimateObjectSizeCost(GraphicsObjectMenu *menu) {
  int frame = menu->controlTimer >> 12;
  int cost = SquarePlusOne16(menu->objectSize);
  if (frame <= cost && (frame & 1))
    PlaySoundEffect(&menu->soundEffects, SOUND_COUNT);
  if (frame > cost)
    frame = cost;
  int balance = cost + GetFreeObjectTileCount(gSaveManagerHigh.game) - frame;
  DrawNumberAlt(gBgLayers, 23, 6, balance, 3, 15);
  if (menu->controlTimer >= (cost + COST_END_DELAY) * 4096) {
    *(MemberCallbackRecord *)&menu->updateCallback = gNoCallback;
    gGraphicsMenuAnimation = 0;
    SetAnimationCallback(menu->controlC84, 0, gNoCallback);
    SetAnimationActive(&menu->nameEditor.buttons[1], 1);
    menu->controlFlags |= GRAPHICS_SCENE_BUSY;
    RestartControlAnimation(&menu->vtable38, 8);
    MemberCallbackRecord cb = target_02205524[CALLBACK_OPEN_ANIMATION_NAME];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->animationEndCallback = cb;
  }
}
