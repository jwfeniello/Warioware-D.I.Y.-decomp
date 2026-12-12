/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetButtonAndUpdatePatternToggle ov018_021f4a18_usa_ast
#define SetControlVisibility target_0200ea20
#define IsPatternInUse target_021ed3c8
#define UpdateAnimationTimer target_0200d814
#define gNoCallback target_020bfc00
#define gArrangementSelectedSlot target_021a2bfc
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

void UpdateAnimationTimer(u8 *);
void SetControlVisibility(void *, s32);
extern MusicCallback gNoCallback; /* empty callback */
extern s32 gArrangementSelectedSlot;           /* selected slot */
extern MusicSong *gMusicSong;
s32 IsPatternInUse(MusicSong *, s32);

/* Ends a button's action: gives `button` the empty callback in callbackA4,
 * resets its motion and clears bit 7 of flags58. Outside ARRANGE_PLAYING
 * it then shows the pattern menu usedSlotMenu if the selected slot is in use
 * (IsPatternInUse returns 1 for every non-blank pattern),
 * else blankSlotMenu. */
void ResetButtonAndUpdatePatternToggle(ArrangementScene *scene, MusicWidget *button)
{
  u8 *control;
  button->callbackA4 = gNoCallback;
  UpdateAnimationTimer(button->motion);
  scene->flags58 &= ~0x80;
  if (scene->mode == ARRANGE_PLAYING)
  {
    return;
  }
  /* usedSlotMenu, assigned in two steps from a byte pointer as the retail
   * register use needs; a single assignment compiles differently. */
  control = (u8 *)scene;
  control = control + 0xB844;
  if (IsPatternInUse(gMusicSong, gArrangementSelectedSlot) != 0)
  {
    SetControlVisibility(control, 1);
    SetControlVisibility(&scene->blankSlotMenu, 0);
    return;
  }
  SetControlVisibility(control, 0);
  SetControlVisibility(&scene->blankSlotMenu, 1);
}
