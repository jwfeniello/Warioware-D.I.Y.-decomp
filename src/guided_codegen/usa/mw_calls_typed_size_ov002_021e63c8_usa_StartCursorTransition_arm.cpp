/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCursorTransition ov002_021e63c8_usa_StartCursorTransition
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
#include "src/guided_codegen/usa/member_callback.h"
struct Flags {
  u8 enabled : 1, other : 7;
};
extern "C" {
extern u8 target_020c0b56, target_020ca010[], target_0219f010[];
void ShowControlWithParams(u8 *, int, int, int, int), ResetMenuSoundState(u8 *, int);
}

extern "C" void StartCursorTransition(
    u8 *scene, MemberCallbackRecord callback, int duration) {
  ((Flags *)(scene + 0x59))->enabled = 1;
  scene[0x58] |= 128;
  if (!duration)
    duration = 16;
  *(u16 *)(scene + 0x2dc50) = duration;
  ShowControlWithParams(scene + 0x2208c, 2, *(u16 *)(scene + 0x2dc50), 8, 1);
  *(MemberCallbackRecord *)(scene + 0x22140) = callback;
  if (target_020c0b56)
    ResetMenuSoundState(target_020ca010, 16);
  target_0219f010[0xd3] = 0;
}
