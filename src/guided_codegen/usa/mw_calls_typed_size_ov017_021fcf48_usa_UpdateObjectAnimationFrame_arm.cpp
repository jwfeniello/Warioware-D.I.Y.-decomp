/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateObjectAnimationFrame ov017_021fcf48_usa_UpdateObjectAnimationFrame
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define GetObjectAnimationByte16 target_02031458
#define GetObjectAnimationByte15 target_020310a4
#define SquarePlusOne16 target_02031868
#define GetFreeObjectTileCount target_0203135c
#define PlaySoundEffect target_02005ba4
#define DrawNumberAlt target_02037ad4
#define SetAnimationCallback target_0200ee5c
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 *target_021cb850;
extern int target_022010b8[], target_021a2ba0;
extern u8 target_021cad24[], target_021a0ad0[];
extern MemberCallbackRecord target_02205524[];
int GetObjectAnimationByte16(u8 *, int, int), GetObjectAnimationByte15(u8 *, int, int),
    SquarePlusOne16(int), GetFreeObjectTileCount(u8 *);
void SetControlVisibility(u8 *, int), SetSpriteAnimationIndex(u8 *, short),
    PlaySoundEffect(u8 *, int), DrawNumberAlt(u8 *, int, int, int, int, int),
    SetAnimationCallback(u8 *, int, MemberCallbackRecord),
    SetAnimationActive(u8 *, int), RestartControlAnimation(u8 *, int);
}

extern "C" void UpdateObjectAnimationFrame(u8 *s,
                                                              u8 *clock) {
  if (!s[0xfbc8])
    return;
  int frame = *(int *)(clock + 12);
  if (frame < 0 && frame >= -32768)
    return;
  u8 **const game = &target_021cb850;
  int count =
      GetObjectAnimationByte16(*game, *(int *)(s + 0xfbd4), *(int *)(s + 0xfbd0));
  int duration = target_022010b8[GetObjectAnimationByte15(*game, *(int *)(s + 0xfbd4),
                                                 *(int *)(s + 0xfbd0))];
  unsigned wrapped = (unsigned)frame % (duration * count);
  *(int *)(clock + 12) = wrapped;
  for (int i = 0; i < 4; i++) {
    u8 *widget = s + 0xbc88 + i * 0x170;
    SetControlVisibility(widget, 1);
    SetSpriteAnimationIndex(widget + 0xc8, (short)(130 + i));
  }
  for (int i = 0; i < 4; i++)
    SetControlVisibility(s + 0xb088 + i * 0xd8, 0);
  int selected = (wrapped / duration) % count;
  SetControlVisibility(s + 0xb088 + selected * 0xd8, 1);
  for (int i = 0; i < count; i++) {
    if (i == selected)
      SetSpriteAnimationIndex((u8 *)((unsigned)(s + 0xbc88 + i * 0x170) + 0xc8),
                      (short)(126 + i));
    else
      SetSpriteAnimationIndex((u8 *)((unsigned)(s + 0xbc88 + i * 0x170) + 0xc8),
                      (short)(122 + i));
  }
}
