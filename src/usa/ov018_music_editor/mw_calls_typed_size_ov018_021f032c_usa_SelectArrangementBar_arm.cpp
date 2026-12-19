/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectArrangementBar ov018_021f032c_usa_SelectArrangementBar
#define SetControlVisibility target_0200ea20
#define gArrangementHighlightedSlot target_021a2bf4
#define PlaySoundEffect target_02005ba4
#define gMusicSong target_021a2c1c
#define gArrangementSelectedSlot target_021a2bfc
#define IsPatternInUse target_021ed3c8
#define SelectArrangementSlot target_021f6df4
#define IsArrangementHighlighting target_021f7928
#define gTouchInput target_020c97d8
#define SetArrangementMode target_021f66a4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetEntryAnimation target_02011960
#define MoveArrangementPlaybackToSlot target_021f6550
#define IsArrangementPlaying target_021f7940
#define GetTouchPosition target_020059b4
#define gArrangementCallbacks target_0220a244
#define gArrangementLayoutX target_0220b5de
#define MoveDisplayObjectTo target_0200f084
#define ShowBarTextThenDefault target_02039814
#define InitTempoTiming target_020346e8
#define NotifyArrangementPattern target_021f5ba0
#define ClearMotion target_0200d814
#define SetMotionOffset target_0200e560
#define RefreshArrangementBarControls_021f3af0 target_021f3af0
#define IsArrangementBarEditable target_021f7a8c
#define HasBlankPatternSlot target_021f7958
#define GetArrangementBarY target_021f44b0
#define GetDisplayObjectX target_0200eed4
#define GetDisplayObjectY target_0200eeec
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
/* NAMES END */
#include "generated/prompt_positions.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern MemberCallbackRecord gArrangementCallbacks[];
extern short gArrangementLayoutX[]; /* layout x, see ArrangementLayout */
extern MusicSong *gMusicSong;
extern u8 gTouchInput[];
extern int gArrangementHighlightedSlot; /* highlighted slot in ARRANGE_HIGHLIGHTING */
extern int gArrangementSelectedSlot; /* selected slot */
void PlaySoundEffect(MusicSound *, int), SetArrangementMode(ArrangementScene *, int),
    SelectArrangementSlot(ArrangementScene *, int, int),
    MoveDisplayObjectTo(MusicWidget *, short, short, unsigned short, int),
    ShowBarTextThenDefault(ArrangementScene *, int), SetSpriteAnimationIndex(u8 *, int),
    SetEntryAnimation(MusicWidget *, int, int), SetControlVisibility(void *, int),
    InitTempoTiming(MusicTiming *, int), MoveArrangementPlaybackToSlot(ArrangementScene *, int),
    NotifyArrangementPattern(ArrangementScene *, int), ClearMotion(u8 *),
    SetMotionOffset(MusicWidget *, short, short),
    RefreshArrangementBarControls_021f3af0(ArrangementScene *);
int IsArrangementHighlighting(ArrangementScene *), IsArrangementPlaying(ArrangementScene *),
    IsArrangementBarEditable(ArrangementScene *, int),
    IsPatternInUse(MusicSong *, int), HasBlankPatternSlot(ArrangementScene *);
short GetArrangementBarY(ArrangementScene *, int), GetDisplayObjectX(MusicWidget *),
    GetDisplayObjectY(MusicWidget *);
unsigned short *GetTouchPosition(u8 *);
}

#define SOUND_SELECT 14
#define SOUND_GRAB 50
#define ANIM_STOPPED_LEFT 142  /* playback button sprites, as the stop button sets them */
#define ANIM_STOPPED_RIGHT 145

/* Callback `field` of widget `w` set from entry `index` of the callback
 * table. */
#define SET_CALLBACK(w, field, index)                                          \
  {                                                                            \
    MemberCallbackRecord cb = gArrangementCallbacks[index];                          \
    cb.encodedThisAdjustment -= 112;                                           \
    *(MemberCallbackRecord *)&(w)->field = cb;                                 \
  }

/* Handles a touch on the slot bar `bar` (its value is the widget index,
 * slot + 25). In ARRANGE_PLAYING it moves playback to that slot if the
 * slot is within the song. In ARRANGE_HIGHLIGHTING it moves the highlight
 * and the cursor widget to it and selects its pattern. Otherwise it
 * selects the slot (dropSlot) and its pattern; in ARRANGE_BAR_SELECTED it
 * ignores slots in use and does nothing more. It shows the pattern menu
 * usedSlotMenu for a slot in use (IsPatternInUse returns 1
 * for every non-blank pattern; with usedSlotButtons[0] while a blank slot is
 * left) or blankSlotMenu for a blank one. If the bar may be edited and bar
 * drags are allowed it starts dragging the bar: records the grab offset
 * and dragSlot, switches to ARRANGE_DRAGGING_BAR, puts the drop marker
 * next to the bar, installs table handlers 55 and 54 on the bar, raises
 * the priority of the buttons and playhead and shows message 0x170003.
 * Touching the selected slot again shows the stopped playback buttons;
 * touching another selects it. */
extern "C" void SelectArrangementBar(ArrangementScene *scene, MusicWidget *bar) {
  if (IsArrangementPlaying(scene) && !IsArrangementHighlighting(scene)) {
    int slot = bar->value - ARRANGE_SLOT_WIDGETS;
    if (slot < (u8)gMusicSong->pattern_count) { /* read unsigned, as retail does */
      SelectArrangementSlot(scene, slot, 0);
      gArrangementSelectedSlot = slot;
      InitTempoTiming(&scene->timing, slot * MUSIC_STEPS);
    }
    return;
  }
  if (IsArrangementHighlighting(scene)) {
    int slot = bar->value - ARRANGE_SLOT_WIDGETS;
    if (slot != gArrangementHighlightedSlot) {
      SetEntryAnimation(&scene->widgets[gArrangementHighlightedSlot], 0, 0);
      gArrangementHighlightedSlot = slot;
      SetEntryAnimation(&scene->widgets[slot], 0, 1);
      short x = gArrangementLayoutX[(gArrangementHighlightedSlot + ARRANGE_SLOT_WIDGETS) * ARRANGE_LAYOUT_SHORTS];
      short y = GetArrangementBarY(scene, gArrangementHighlightedSlot); /* the bar's y */
      MoveDisplayObjectTo(&scene->widgets[ARRANGE_SLOT_CURSOR], x, y, 8, 4);
      MoveArrangementPlaybackToSlot(scene, gArrangementHighlightedSlot);
      PlaySoundEffect(&scene->soundEffects, SOUND_SELECT);
    }
    return;
  }
  int slot = bar->value - ARRANGE_SLOT_WIDGETS;
  scene->dropSlot = slot;
  if (scene->mode == ARRANGE_BAR_SELECTED && IsPatternInUse(gMusicSong, slot))
    return;
  MoveArrangementPlaybackToSlot(scene, slot);
  if (scene->mode == ARRANGE_BAR_SELECTED) {
    if (slot != gArrangementSelectedSlot)
      PlaySoundEffect(&scene->soundEffects, SOUND_SELECT);
    SelectArrangementSlot(scene, slot, 0);
    NotifyArrangementPattern(scene, slot);
    return;
  }
  if (IsPatternInUse(gMusicSong, slot)) {
    SetControlVisibility(&scene->usedSlotMenu, 1);
    SetControlVisibility(&scene->blankSlotMenu, 0);
    if (HasBlankPatternSlot(scene))
      SetControlVisibility(&scene->usedSlotButtons[0], 1);
    else
      SetControlVisibility(&scene->usedSlotButtons[0], 0);
  } else {
    SetControlVisibility(&scene->usedSlotMenu, 0);
    SetControlVisibility(&scene->blankSlotMenu, 1);
  }
  if (!IsArrangementBarEditable(scene, slot) || !scene->barDragAllowed) {
    if (slot != gArrangementSelectedSlot)
      PlaySoundEffect(&scene->soundEffects, SOUND_SELECT);
    SetArrangementMode(scene, ARRANGE_NORMAL);
    if (!scene->barDragAllowed) {
      if (IsPatternInUse(gMusicSong, slot)) {
        SetControlVisibility(&scene->usedSlotMenu, 1);
        SetControlVisibility(&scene->blankSlotMenu, 0);
      } else {
        SetControlVisibility(&scene->usedSlotMenu, 0);
        SetControlVisibility(&scene->blankSlotMenu, 1);
      }
    }
  } else {
    /* Start dragging the bar. */
    PlaySoundEffect(&scene->soundEffects, SOUND_SELECT);
    int touchX = GetTouchPosition(gTouchInput)[0],
        touchY = GetTouchPosition(gTouchInput)[1];
    short x = GetDisplayObjectX(bar), y = GetDisplayObjectY(bar);
    scene->grabX = touchX - x; /* touch offset inside the bar */
    scene->grabY = touchY - y;
    scene->dragSlot = slot;
    SetArrangementMode(scene, ARRANGE_DRAGGING_BAR);
    ClearMotion(scene->widgets[ARRANGE_DROP_MARKER].motion);
    scene->widgets[ARRANGE_DROP_MARKER].x = x + 10;
    scene->widgets[ARRANGE_DROP_MARKER].y = y;
    SetMotionOffset(&scene->widgets[ARRANGE_DROP_MARKER], 0, 0);
    SET_CALLBACK(bar, callback74, 55);
    SET_CALLBACK(bar, callback5C, 54);
    scene->barDragActive = 1;
    PlaySoundEffect(&scene->soundEffects, SOUND_GRAB);
    scene->dragX = 0;
    scene->dragY = 0;
    scene->drag22454 = 0;
    scene->widgets[ARRANGE_PLAYHEAD].priority = 2;
    scene->widgetsA90C[0].priority = 1;
    scene->widgetsA90C[1].priority = 1;
    scene->widgetsCADC[0].priority = 1;
    scene->widgetsCADC[1].priority = 1;
    ShowBarTextThenDefault(scene, GetMessageString(gMessageBank, 0x170003));
  }
  if (slot == gArrangementSelectedSlot) {
    if (!IsArrangementPlaying(scene) && !IsArrangementHighlighting(scene)) {
      SetSpriteAnimationIndex(scene->widgetsCE94[8].image, ANIM_STOPPED_LEFT);
      SetSpriteAnimationIndex(scene->widgetsCE94[9].image, ANIM_STOPPED_RIGHT);
      scene->widgetsCE94[8].motionFlags |= 4;
      scene->widgetsCE94[9].motionFlags |= 4;
    }
  } else {
    SelectArrangementSlot(scene, slot, 0);
    RefreshArrangementBarControls_021f3af0(scene);
  }
}
