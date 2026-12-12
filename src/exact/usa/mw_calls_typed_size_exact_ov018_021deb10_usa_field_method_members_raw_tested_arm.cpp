/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetInstrumentPickerSprites ov018_021deb10_usa_field_method_members_raw
#define UpdateAnimationTimer target_0200d814
#define SetControlVisibility target_0200ea20
#define SetWidgetPosition target_0200e560
#define SetEntryAnimation target_02011960
#define CopySoundTrackIcon target_021dee6c
#define SetSpriteAnimationIndex target_0200aa2c
#define DrawInstrumentGroupIcons target_021dfe80
/* NAMES END */
typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern "C" void SetSpriteAnimationIndex(void *, s16);
extern "C" void UpdateAnimationTimer(void *);
extern "C" void SetWidgetPosition(void *, s32, s32);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void SetEntryAnimation(void *, s32, s32);
extern "C" void CopySoundTrackIcon(void *, void *);
extern "C" void DrawInstrumentGroupIcons(void *);

/* SetControlVisibility (0200ea20) called as a member function of the widget
 * list, as in the matched translation: the call's relocation names the
 * method, and a plain call would change it. */
struct Object_0200ea20 {
  void method_0200ea20(s32);
};
#define LIST_SET_VISIBLE(list, visible) ((Object_0200ea20 *)(list))->method_0200ea20(visible)

/* Sets bit 0 of a widget's drawFlags to `on` (a bitfield in the original
 * translation). */
#define SET_DRAWN(widget, on) ((widget)->drawFlags = (u8)(((widget)->drawFlags & ~1) | (on)))

/* Resets the picker to the instrument (or kit) in `instrument`: shows the
 * page for the track (melodic or rhythm), resets every widget on it, hides
 * the chosen group's tab and puts the highlighted tab, the group marker and
 * the cursor on the chosen group and button, places the two swap icons,
 * then redraws the instrument icons and the two swap icons' tiles and
 * stops the demo phrase. */
extern "C" void ResetInstrumentPickerSprites(MusicInstrumentPicker *picker) {
  LIST_SET_VISIBLE(&picker->list380, picker->track != MUSIC_RHYTHM_TRACK);
  LIST_SET_VISIBLE(&picker->list3DD8, picker->track == MUSIC_RHYTHM_TRACK);
  if (picker->track != MUSIC_RHYTHM_TRACK) {
    int i = 0;
    do {
      MusicWidget *widget = &picker->widgets458[i];
      SetEntryAnimation(widget, 0, 0);
      SetControlVisibility(widget, 1);
      UpdateAnimationTimer(widget->motion);
      i++;
      SET_DRAWN(widget, 1);
    } while (i < 40);
    u8 instrument = picker->instrument;
    MusicWidget *tab = &picker->widgets458[6 - instrument / MUSIC_INSTRUMENT_GROUP];
    SET_DRAWN(tab, 0);
    MusicWidget *button = &picker->widgets458[instrument % MUSIC_INSTRUMENT_GROUP + 10];
    picker->widgets458[8].x = 0;
    picker->widgets458[8].motionX = tab->x;
    SetSpriteAnimationIndex(picker->widgets458[8].image, tab->animation);
    MusicMotion *markerMotion = (MusicMotion *)picker->widgets458[9].motion;
    markerMotion->x = 0;
    markerMotion->y = 0;
    picker->widgets458[9].x = tab->x;
    picker->widgets458[9].y = 0x34;
    picker->widgets458[35].x = 0;
    picker->widgets458[35].y = 0;
    picker->widgets458[35].motionX = button->x;
    picker->widgets458[35].motionY = button->y;
    SET_DRAWN(&picker->widgets458[7], 0);
    UpdateAnimationTimer(picker->widgets458[38].motion);
    SET_DRAWN(&picker->widgets458[38], 0);
    SET_DRAWN(&picker->widgets458[18], 0);
    picker->widgets458[18].x = 0x29;
    picker->widgets458[18].y = 0x78;
    picker->widgets458[19].x = 0x40;
    picker->widgets458[19].y = 0x48;
    SetWidgetPosition(&picker->widgets458[19], -0x17, 0x30);
    picker->base.flags &= ~0x80;
  } else {
    int i = 0;
    do {
      MusicWidget *widget = &picker->widgets3EB0[i];
      SetEntryAnimation(widget, 0, 0);
      SetControlVisibility(widget, 1);
      SET_DRAWN(widget, 1);
      UpdateAnimationTimer(widget->motion);
      i++;
    } while (i < 47);
    MusicWidget *button = &picker->widgets3EB0[picker->instrument % MUSIC_INSTRUMENT_GROUP + 1];
    picker->widgets3EB0[42].x = 0;
    picker->widgets3EB0[42].y = 0;
    picker->widgets3EB0[42].motionX = button->x;
    picker->widgets3EB0[42].motionY = button->y;
    UpdateAnimationTimer(picker->widgets3EB0[45].motion);
    SET_DRAWN(&picker->widgets3EB0[45], 0);
    SET_DRAWN(&picker->widgets3EB0[9], 0);
    picker->widgets3EB0[9].x = 0x29;
    picker->widgets3EB0[9].y = 0x68;
    picker->widgets3EB0[10].x = 0x40;
    picker->widgets3EB0[10].y = 0x38;
    SetWidgetPosition(&picker->widgets3EB0[10], -0x17, 0x30);
    picker->base.flags &= ~0x80;
  }
  DrawInstrumentGroupIcons(picker);
  CopySoundTrackIcon(picker, picker->track != MUSIC_RHYTHM_TRACK ? &picker->widgets458[18] : &picker->widgets3EB0[9]);
  CopySoundTrackIcon(picker, picker->track != MUSIC_RHYTHM_TRACK ? &picker->widgets458[19] : &picker->widgets3EB0[10]);
  picker->demoStep = PICKER_DEMO_STEPS;
}
