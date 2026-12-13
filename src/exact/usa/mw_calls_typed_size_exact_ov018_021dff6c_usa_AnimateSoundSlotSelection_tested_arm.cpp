/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowInstrumentGroup ov018_021dff6c_usa_AnimateSoundSlotSelection
#define PushShownMotionKeyframe target_0200d75c
#define ClearMotion target_0200d814
#define PushMotionKeyframe target_0200d78c
#define SetControlVisibility target_0200ea20
#define DrawInstrumentGroupIcons target_021dfe80
#define PlaySoundEffect target_02005ba4
/* NAMES END */

typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern "C" {
void SetControlVisibility(MusicWidget *, int), ClearMotion(u8 *),
    PushShownMotionKeyframe(u8 *, int, int, int, int, int),
    PushMotionKeyframe(u8 *, int, int, int, int, int, int), DrawInstrumentGroupIcons(MusicInstrumentPicker *),
    PlaySoundEffect(MusicSound *, int);
}

#define SOUND_GROUP_CHANGE 97

/* Switches the picker to the instrument group of the pressed tab (its
 * value): instrument becomes group * 8; the cursor (widgets458[35], or
 * widgets3EB0[42] for the rhythm track) is shown only if the track's
 * instrument in the shown pattern is in that group. Then slides the group
 * marker (widgets458[9]) and the highlighted tab ([8]) to the tab, animates
 * the old and new tabs (group g at widgets458[6 - g]), redraws the
 * instrument icons and plays sound effect 97. */
extern "C" void ShowInstrumentGroup(MusicInstrumentPicker *picker, MusicWidget *tab) {
  u8 previous = picker->instrument;
  picker->instrument = tab->value << 3;
  SetControlVisibility(picker->track != MUSIC_RHYTHM_TRACK ? &picker->widgets458[35] : &picker->widgets3EB0[42],
                       ((unsigned)picker->instrument >> 3) ==
                           ((unsigned)(u8)picker->song->patterns[picker->pattern].instrument[picker->track] >> 3));
  MusicWidget *marker = &picker->widgets458[9];
  short start = marker->motionX;
  short end = tab->x;
  if (marker->x)
    start = marker->x;
  marker->x = 0;
  ClearMotion(marker->motion);
  PushShownMotionKeyframe(marker->motion, 0, -1, start, 0, 4);
  PushShownMotionKeyframe(marker->motion, 8, -1, end, 0, 0);
  MusicWidget *highlight = &picker->widgets458[8];
  short frame = tab->value + 66 + highlight->animationOffset;
  highlight->x = 0;
  ClearMotion(highlight->motion);
  PushShownMotionKeyframe(highlight->motion, 0, -1, start, 0, 1);
  PushShownMotionKeyframe(highlight->motion, 2, -1, start, -6, 0);
  PushShownMotionKeyframe(highlight->motion, 5, frame, end, -6, 1);
  PushShownMotionKeyframe(highlight->motion, 7, -1, end, 0, 1);
  MusicWidget *tabs = picker->widgets458;
  MusicWidget *oldTab = &tabs[6 - ((unsigned)previous >> 3)];
  MusicWidget *newTab = &tabs[6 - ((unsigned)picker->instrument >> 3)];
  ClearMotion(oldTab->motion);
  PushMotionKeyframe(oldTab->motion, 0, -1, 0, 0, 0, 0);
  PushMotionKeyframe(oldTab->motion, 5, -1, 0, 0, 0, 1);
  ClearMotion(newTab->motion);
  PushMotionKeyframe(newTab->motion, 0, -1, 0, 0, 0, 1);
  PushMotionKeyframe(newTab->motion, 5, -1, 0, 0, 0, 0);
  DrawInstrumentGroupIcons(picker);
  PlaySoundEffect(&picker->base.sound, SOUND_GROUP_CHANGE);
}
