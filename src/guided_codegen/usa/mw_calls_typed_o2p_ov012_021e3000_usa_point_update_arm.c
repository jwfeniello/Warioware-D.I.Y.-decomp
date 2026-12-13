/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartControlSpriteAnimation ov012_021e3000_usa_point_update
#define SetSpriteAnimationIndex target_0200aa2c_a2
#define MoveWidgetToAbsolutePositionAlt target_0200f084_a5
#define RestartControlAnimation target_0200f274_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern u8 gMakerCallbacks[];
extern void SetSpriteAnimationIndex(void *, s16);
extern void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
extern void RestartControlAnimation(void *, u16);

#define PREVIEW_SPRITE_MOVING 0xCA
/* Callback table entry 66 (byte offset 0x210). */
#define CALLBACK_ENTRY (66 * 8)

/* Moves the first sprite of both length previews to (200, 104) over 60
 * frames with its moving animation, and runs the length picker's
 * animation for 60 frames with callback 66 at its end. */
void RestartControlSpriteAnimation(MicrogameMaker *scene)

{
  SetSpriteAnimationIndex(scene->shortPreview[0].image,PREVIEW_SPRITE_MOVING);
  MoveWidgetToAbsolutePositionAlt(&scene->shortPreview[0],200,0x68,0x3c,'\x01');
  SetSpriteAnimationIndex(scene->longPreview[0].image,PREVIEW_SPRITE_MOVING);
  MoveWidgetToAbsolutePositionAlt(&scene->longPreview[0],200,0x68,0x3c,'\x01');
  RestartControlAnimation(&scene->lengthPicker,0x3c);
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(gMakerCallbacks+CALLBACK_ENTRY));
      point.y = ((*(s32 *)(gMakerCallbacks+CALLBACK_ENTRY+4))) - SCENE_CALLBACK_ADJUST;
      *(struct Point *)&(scene->lengthPicker.done) = point;
  }
  return;
}
