/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetArrangementMode ov018_021f66a4_usa_recovered_operand
#define SetControlVisibility target_0200ea20_a2
#define gArrangementHighlightedSlot target_021a2bf4
#define GetArrangementBarY target_021f44b0_a2
#define SetEntryAnimation target_02011960_a3
#define gMusicSong target_021a2c1c
#define MoveWidgetToAbsolutePositionAlt target_0200f084_a5
#define IsPatternInUse target_021ed3c8_a2
#define HasBlankPatternSlot target_021f7958_a1
#define SetArrangementButtonsEnabled target_021f75bc_a2
#define gArrangementSelectedSlot target_021a2bfc
#define gArrangementLayoutX target_0220b5de
#define RefreshArrangementBarControls_021f3af0 target_021f3af0_a1
#define RefreshArrangementStripPositions target_021f3c7c_a1
#define MoveArrangementPlaybackToSlot target_021f6550_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern s16 GetArrangementBarY(ArrangementScene *, s32);
extern s32 IsPatternInUse(MusicSong *, s32);
extern s32 HasBlankPatternSlot(ArrangementScene *);
extern s32 gArrangementHighlightedSlot; /* highlighted slot in ARRANGE_HIGHLIGHTING */
extern s32 gArrangementSelectedSlot; /* selected slot */
extern MusicSong *gMusicSong;
extern u8 target_0220ad1c[]; /* layout records of songSettings */
extern s16 gArrangementLayoutX[]; /* x of the arrangement layout records */
extern void SetControlVisibility(void *, s32);
extern void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, int);
extern void SetEntryAnimation(void *, s32, s32);
extern void RefreshArrangementBarControls_021f3af0(ArrangementScene *);
extern void RefreshArrangementStripPositions(ArrangementScene *);
extern void MoveArrangementPlaybackToSlot(ArrangementScene *, u32);
extern void SetArrangementButtonsEnabled(ArrangementScene *, s32);

/* Bit 7 of a widget's flags, set and cleared next to the visibility calls;
 * probably hidden or disabled. */
#define FLAG_OFF 0x80
/* x of the bar of slot `slot` (layout record 25 + slot). */
#define SLOT_BAR_X(slot) (gArrangementLayoutX[((slot) + ARRANGE_SLOT_WIDGETS) * ARRANGE_LAYOUT_SHORTS])
/* x and y of record 1 of target_0220ad1c (songSettings[1]). */
#define OPTION_X (*(s16 *)(target_0220ad1c + 0x42))
#define OPTION_Y (*(s16 *)(target_0220ad1c + 0x44))
#define CURSOR (&scene->widgets[ARRANGE_SLOT_CURSOR])
#define DROP_MARKER (&scene->widgets[ARRANGE_DROP_MARKER])

/* Switches the arrangement scene to `mode` (enum ArrangementMode) and
 * shows, hides and moves its controls to match: the slot menus (usedSlotMenu
 * for a slot in use, blankSlotMenu for a blank one), the copy button
 * usedSlotButtons[0], listC124 / listC64C, the slot cursor and the drop
 * marker. ARRANGE_BAR_SELECTED, ARRANGE_DRAGGING_BAR and
 * ARRANGE_DRAGGING_END put widgetsC1FC[2] on the bar of selectSlot,
 * dragSlot or the last pattern; ARRANGE_HIGHLIGHTING marks the highlighted
 * slot and moves playback there. ARRANGE_BAR_SELECTED also switches the
 * panel layout, hides the undo buttons widgetsCADC, the end marker and
 * the tempo knob songSettings[5] and moves songSettings[1] 32 px down;
 * leaving it undoes that. */
void SetArrangementMode(ArrangementScene *scene, u32 mode)

{
  u32 pattern_count;
  short x;
  short bar_y;
  int result;
  int slot;
  u32 previous_mode;

  previous_mode = scene->mode;
  scene->mode = mode;
  switch(mode) {
  case ARRANGE_NORMAL:
    result = IsPatternInUse(gMusicSong, gArrangementSelectedSlot);
    if (result != 0) {
      SetControlVisibility(&scene->usedSlotMenu, 1);
      SetControlVisibility(&scene->blankSlotMenu, 0);
    }
    else {
      SetControlVisibility(&scene->usedSlotMenu, 0);
      SetControlVisibility(&scene->blankSlotMenu, 1);
    }
    result = HasBlankPatternSlot(scene);
    if (result != 0) {
      SetControlVisibility(&scene->usedSlotButtons[0], 1);
    }
    else {
      SetControlVisibility(&scene->usedSlotButtons[0], 0);
    }
    SetControlVisibility(&scene->listC64C, 0);
    SetControlVisibility(&scene->listC124, 0);
    scene->widgetList.flags = scene->widgetList.flags & ~FLAG_OFF;
    SetControlVisibility(CURSOR, 1);
    SetControlVisibility(DROP_MARKER, 0);
    scene->widgetsA90C[1].flags = scene->widgetsA90C[1].flags & ~FLAG_OFF;
    scene->widgetsA90C[0].flags = scene->widgetsA90C[0].flags & ~FLAG_OFF;
    break;
  case ARRANGE_PLAYING:
    SetControlVisibility(&scene->usedSlotMenu, 0);
    SetControlVisibility(&scene->blankSlotMenu, 0);
    SetControlVisibility(&scene->listC124, 0);
    SetControlVisibility(&scene->listC64C, 0);
    scene->widgetList.flags = scene->widgetList.flags & ~FLAG_OFF;
    SetControlVisibility(CURSOR, 1);
    SetControlVisibility(DROP_MARKER, 0);
    scene->widgetsA90C[1].flags = scene->widgetsA90C[1].flags & ~FLAG_OFF;
    scene->widgetsA90C[0].flags = scene->widgetsA90C[0].flags & ~FLAG_OFF;
    break;
  case ARRANGE_BAR_SELECTED:
    SetControlVisibility(&scene->usedSlotMenu, 0);
    SetControlVisibility(&scene->blankSlotMenu, 0);
    SetControlVisibility(&scene->listC124, 1);
    SetControlVisibility(&scene->listC64C, 0);
    SetControlVisibility(&scene->widgetsC1FC[0], 1);
    SetControlVisibility(&scene->widgetsC1FC[1], 1);
    slot = scene->selectSlot;
    bar_y = GetArrangementBarY(scene, slot);
    scene->widgetsC1FC[2].x = SLOT_BAR_X(slot);
    scene->widgetsC1FC[2].y = bar_y;
    scene->widgetList.flags = scene->widgetList.flags & ~FLAG_OFF;
    SetControlVisibility(CURSOR, 1);
    SetControlVisibility(DROP_MARKER, 0);
    scene->widgetsA90C[1].flags = scene->widgetsA90C[1].flags | FLAG_OFF;
    scene->widgetsA90C[0].flags = scene->widgetsA90C[0].flags | FLAG_OFF;
    break;
  case ARRANGE_DRAGGING_BAR:
    result = IsPatternInUse(gMusicSong, scene->dropSlot);
    if (result != 0) {
      SetControlVisibility(&scene->usedSlotMenu, 1);
      SetControlVisibility(&scene->blankSlotMenu, 0);
    }
    else {
      SetControlVisibility(&scene->usedSlotMenu, 0);
      SetControlVisibility(&scene->blankSlotMenu, 1);
    }
    result = HasBlankPatternSlot(scene);
    if (result != 0) {
      SetControlVisibility(&scene->usedSlotButtons[0], 1);
    }
    else {
      SetControlVisibility(&scene->usedSlotButtons[0], 0);
    }
    SetControlVisibility(&scene->listC124, 1);
    SetControlVisibility(&scene->listC64C, 0);
    SetControlVisibility(&scene->widgetsC1FC[0], 0);
    SetControlVisibility(&scene->widgetsC1FC[1], 0);
    slot = scene->dragSlot;
    bar_y = GetArrangementBarY(scene, slot);
    scene->widgetsC1FC[2].x = SLOT_BAR_X(slot);
    scene->widgetsC1FC[2].y = bar_y;
    scene->widgetList.flags = scene->widgetList.flags & ~FLAG_OFF;
    SetControlVisibility(CURSOR, 0);
    SetControlVisibility(DROP_MARKER, 1);
    scene->widgetsA90C[1].flags = scene->widgetsA90C[1].flags | FLAG_OFF;
    scene->widgetsA90C[0].flags = scene->widgetsA90C[0].flags | FLAG_OFF;
    break;
  case ARRANGE_DRAGGING_END:
    SetControlVisibility(&scene->usedSlotMenu, 0);
    SetControlVisibility(&scene->blankSlotMenu, 0);
    SetControlVisibility(&scene->listC124, 1);
    SetControlVisibility(&scene->listC64C, 0);
    SetControlVisibility(&scene->widgetsC1FC[0], 0);
    SetControlVisibility(&scene->widgetsC1FC[1], 0);
    pattern_count = (u8)gMusicSong->pattern_count;
    bar_y = GetArrangementBarY(scene, pattern_count - 1);
    scene->widgetsC1FC[2].x = SLOT_BAR_X(pattern_count - 1);
    scene->widgetsC1FC[2].y = bar_y;
    scene->widgetList.flags = scene->widgetList.flags & ~FLAG_OFF;
    SetControlVisibility(CURSOR, 1);
    SetControlVisibility(DROP_MARKER, 0);
    scene->widgetsA90C[1].flags = scene->widgetsA90C[1].flags | FLAG_OFF;
    scene->widgetsA90C[0].flags = scene->widgetsA90C[0].flags | FLAG_OFF;
    break;
  case ARRANGE_HIGHLIGHTING:
    SetControlVisibility(&scene->usedSlotMenu, 0);
    SetControlVisibility(&scene->blankSlotMenu, 0);
    SetControlVisibility(&scene->listC124, 0);
    SetControlVisibility(&scene->listC64C, 1);
    SetEntryAnimation(&scene->widgets[gArrangementHighlightedSlot], 0, 0);
    SetEntryAnimation(&scene->widgets[gArrangementHighlightedSlot], 0, 1);
    x = SLOT_BAR_X(gArrangementHighlightedSlot);
    bar_y = GetArrangementBarY(scene, gArrangementHighlightedSlot);
    MoveWidgetToAbsolutePositionAlt(CURSOR, x, (int)bar_y, 0, 4);
    MoveArrangementPlaybackToSlot(scene, gArrangementHighlightedSlot);
    scene->widgetList.flags = scene->widgetList.flags & ~FLAG_OFF;
    SetControlVisibility(CURSOR, 1);
    SetControlVisibility(DROP_MARKER, 0);
  }
  if (scene->mode == ARRANGE_BAR_SELECTED) {
    SetArrangementButtonsEnabled(scene, 0);
    SetControlVisibility(&scene->widgetsCADC[0], 0);
    SetControlVisibility(&scene->widgetsCADC[1], 0);
    scene->widgets[ARRANGE_END_MARKER].flags = scene->widgets[ARRANGE_END_MARKER].flags | FLAG_OFF;
    SetEntryAnimation(&scene->songSettings[5], 0, 2);
    scene->songSettings[5].flags = scene->songSettings[5].flags | FLAG_OFF;
    MoveWidgetToAbsolutePositionAlt(&scene->songSettings[1], OPTION_X,
                                    (s16)(OPTION_Y + 0x20), 8, 4);
    scene->songSettings[1].flags = scene->songSettings[1].flags | FLAG_OFF;
  }
  else {
    if (previous_mode == ARRANGE_BAR_SELECTED) {
      SetArrangementButtonsEnabled(scene, 1);
    }
    SetControlVisibility(&scene->widgetsCADC[0], 1);
    SetControlVisibility(&scene->widgetsCADC[1], 1);
    scene->widgets[ARRANGE_END_MARKER].flags = scene->widgets[ARRANGE_END_MARKER].flags & ~FLAG_OFF;
    SetEntryAnimation(&scene->songSettings[5], 0, 0);
    scene->songSettings[5].flags = scene->songSettings[5].flags & ~FLAG_OFF;
    if (previous_mode == ARRANGE_BAR_SELECTED) {
      /* Volatile reads keep the retail load order. */
      int optionX = *(volatile s16 *)(target_0220ad1c + 0x42);
      int optionY = *(volatile s16 *)(target_0220ad1c + 0x44);
      MoveWidgetToAbsolutePositionAlt(&scene->songSettings[1], optionX, optionY, 8, 4);
    }
    scene->songSettings[1].flags = scene->songSettings[1].flags & ~FLAG_OFF;
  }
  RefreshArrangementBarControls_021f3af0(scene);
  RefreshArrangementStripPositions(scene);
}
