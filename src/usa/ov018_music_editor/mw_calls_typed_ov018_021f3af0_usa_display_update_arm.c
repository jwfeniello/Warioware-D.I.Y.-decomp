/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshArrangementBarControls_021f3af0 ov018_021f3af0_usa_display_update
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define IsPatternInUse target_021ed3c8
#define IsSoundOptionFlag4Clear target_021f79c0
#define gArrangementSelectedSlot target_021a2bfc
#define gEditLock target_021a2c24
#define IsArrangementBarEditable target_021f7a8c
#define gMusicSong target_021a2c1c
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern s32 IsPatternInUse(MusicSong *, s32);
extern s32 IsSoundOptionFlag4Clear(ArrangementScene *);
extern s32 IsArrangementBarEditable(ArrangementScene *, s32);
extern s32 gArrangementSelectedSlot; /* selected slot */
extern MusicSong *gMusicSong;
extern s32 gEditLock; /* edit lock, MUSIC_EDIT_* */
extern void SetControlVisibility(void *, s32);
extern void SetEntryAnimation(MusicWidget *, s32, s32);

#define ANIM_ENABLED 0
#define ANIM_DISABLED 2 /* probably the greyed-out frame */

/* Refreshes the controls that depend on the selected slot. While the song
 * is locked (MUSIC_EDIT_LOCKED): shows the pattern menu usedSlotMenu only if
 * the slot's pattern is in use (IsPatternInUse returns 1
 * for every non-blank pattern), sets bit 7 of songSettings[1]'s flags,
 * greys the tempo knob songSettings[5] and usedSlotButtons[2], and hides
 * usedSlotButtons[0], [1] and blankSlotButtons[0], [1]. Otherwise it greys the
 * tempo knob when IsSoundOptionFlag4Clear returns 0, and when the slot's
 * bar may not be edited hides those four widgets and greys
 * usedSlotButtons[2]; else gives usedSlotButtons[2] animation 0. */
void RefreshArrangementBarControls_021f3af0(ArrangementScene *scene)
{
  s32 inactive;
  s32 result; /* a call result, or an animation index */

  if (gEditLock == MUSIC_EDIT_LOCKED) {
    inactive = IsPatternInUse(gMusicSong, gArrangementSelectedSlot);
    if (inactive) {
      SetControlVisibility(&scene->usedSlotMenu, 1);
    }
    else {
      SetControlVisibility(&scene->usedSlotMenu, 0);
    }
    scene->songSettings[1].flags |= 0x80;
    SetEntryAnimation(&scene->songSettings[5], 0, ANIM_DISABLED);
    SetControlVisibility(&scene->usedSlotButtons[0], 0);
    SetControlVisibility(&scene->usedSlotButtons[1], 0);
    if (gEditLock != MUSIC_EDIT_LOCKED) result = ANIM_ENABLED; else result = ANIM_DISABLED;
    SetEntryAnimation(&scene->usedSlotButtons[2], 0, result);
    SetControlVisibility(&scene->blankSlotButtons[0], 0);
    SetControlVisibility(&scene->blankSlotButtons[1], 0);
    return;
  }
  result = IsSoundOptionFlag4Clear(scene);
  if (result == 0) {
    SetEntryAnimation(&scene->songSettings[5], 0, ANIM_DISABLED);
  }
  result = IsArrangementBarEditable(scene, gArrangementSelectedSlot);
  if (result == 0) {
    SetControlVisibility(&scene->usedSlotButtons[0], 0);
    SetControlVisibility(&scene->usedSlotButtons[1], 0);
    SetEntryAnimation(&scene->usedSlotButtons[2], 0, ANIM_DISABLED);
    SetControlVisibility(&scene->blankSlotButtons[0], 0);
    SetControlVisibility(&scene->blankSlotButtons[1], 0);
    return;
  }
  SetEntryAnimation(&scene->usedSlotButtons[2], 0, ANIM_ENABLED);
  return;
}
