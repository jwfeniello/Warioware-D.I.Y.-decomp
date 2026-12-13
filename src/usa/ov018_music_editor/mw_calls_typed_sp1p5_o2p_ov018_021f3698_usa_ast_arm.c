/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTempoIndexDigits ov018_021f3698_usa_ast
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
#define SetControlVisibility target_0200ea20
#define IsArrangementModeAtMost2 target_021f79a0
#define GetShownSongTempo target_021f78a0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;
#include "wwdiy/music_editor.h"

/* _s32_div_f returns the remainder in r1; this view of it returns the
 * quotient/remainder pair so the remainder is its high word. */
extern u64 target_020b3f68_pair();
#define REMAINDER(a, b) ((u32)(((u64)target_020b3f68_pair(a, b)) >> 32))
s32 _s32_div_f(s32, s32);
s32 IsArrangementModeAtMost2(ArrangementScene *);
u8 GetShownSongTempo(ArrangementScene *);
void SetSpriteAnimationIndex(u8 *, s16);
void SetControlVisibility(MusicWidget *, s32);

#define ANIM_DIGIT 0x185 /* + digit, as the time digits */

/* Outside modes 0-2, shows the tempo as BPM / 10 (tempo index + 6) in two
 * digit sprites: songSettings[2] the tens (hidden below 10) and
 * songSettings[3] the units. */
void UpdateTempoIndexDigits(ArrangementScene *scene)
{
  s32 value;
  u8 *tens;
  if (IsArrangementModeAtMost2(scene) != 0)
  {
    return;
  }
  value = GetShownSongTempo(scene) + 6;
  /* songSettings[2] (0xB284), assigned in two steps from a byte pointer as
   * the retail register use needs; a single typed assignment compiles
   * differently. */
  tens = (u8 *)scene;
  tens = tens + 0xB284;
  if (value < 10)
  {
    SetControlVisibility((MusicWidget *)tens, 0);
    SetSpriteAnimationIndex(scene->songSettings[3].image, (s16) (value + ANIM_DIGIT));
    return;
  }
  SetControlVisibility((MusicWidget *)tens, 1);
  SetSpriteAnimationIndex(scene->songSettings[2].image, (s16) (_s32_div_f(value, 10) + ANIM_DIGIT));
  SetSpriteAnimationIndex(scene->songSettings[3].image, (s16) (REMAINDER(value, 10) + ANIM_DIGIT));
}
