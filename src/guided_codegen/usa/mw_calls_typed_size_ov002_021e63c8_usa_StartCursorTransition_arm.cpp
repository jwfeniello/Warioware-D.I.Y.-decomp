/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartClosingFade ov002_021e63c8_usa_StartCursorTransition
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/shop.h"

extern "C" {
/* data_020c0b56: set by ExitShop (see gShopEntryMode); data_020ca010: the
 * sound system ResetMenuSoundState works on; data_0219f010 + 0xD3: a flag
 * of main (FocusSelectedMenuSlot sets it). */
extern u8 target_020c0b56, target_020ca010[], target_0219f010[];
void ShowControlWithParams(SceneFade *, int, int, int, int), ResetMenuSoundState(u8 *, int);
}

/* The shop's closing transition: locks the scene control (flag21 bit 0
 * and SCENE_CONTROL_LOCKED), fades the screens out over `frames` (16 when
 * 0; kept in transitionFrames) and runs `then` when the fade ends. Resets
 * the menu sound when data_020c0b56 is set and clears the flag at
 * data_0219f010 + 0xD3. */
extern "C" void StartClosingFade(ShopScene *scene, MemberCallbackRecord then, int frames) {
  scene->base.control.flag21 = 1;
  scene->base.control.flags |= SCENE_CONTROL_LOCKED;
  if (!frames)
    frames = 16;
  scene->transitionFrames = frames;
  ShowControlWithParams(&scene->fade, SCENE_FADE_OUT, scene->transitionFrames, 8, 1);
  *(MemberCallbackRecord *)&scene->fade.done = then;
  if (target_020c0b56)
    ResetMenuSoundState(target_020ca010, 16);
  target_0219f010[0xd3] = 0;
}
