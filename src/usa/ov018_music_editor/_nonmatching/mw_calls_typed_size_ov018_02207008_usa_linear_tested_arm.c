/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov018_02207008 ov018_02207008_usa_linear
#define gArrangementLayout target_0220b5dc
#define gArrangementC1FCLayout target_0220a964
#define gArrangementC724Layout target_0220a71c
#define gArrangementPlaybackLayout target_0220ac1c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

/* The arrangement scene's callback table (ArrangementScene): 119 member
 * functions, {function, `this` adjustment}. */
#define gArrangementCallbacks target_0220a244
/* The layout tables of the scene's widgets, one ArrangementLayout a widget,
 * by the array each belongs to (LOAD_WIDGETS in the
 * scene's set-up); gArrangementLayout is that of `widgets`. */
#define gSongSettingsLayout   target_0220ad1c /* songSettings (6) */
#define gUsedSlotLayout       target_0220a8a4 /* usedSlotButtons (3) */
#define gBlankSlotLayout      target_0220a69c /* blankSlotButtons (2) */
#define gC1FCLayout           gArrangementC1FCLayout /* widgetsC1FC (3) */
#define gC724Layout           gArrangementC724Layout /* widgetsC724 (2) */
#define gUndoButtonLayout     target_0220a79c /* widgetsCADC (2); [0] is the undo button */
#define gPlaybackLayout           gArrangementPlaybackLayout /* widgetsA90C (4): stop, play, play toggle */
#define gTrackPickerLayout    target_0220b29c /* trackPicker (13) */
#define gVolumePickerLayout   target_0220ae9c /* volumePicker (8) */
#define gPanPickerLayout      target_0220b09c /* panPicker (8) */
extern u8 gArrangementCallbacks[], gSongSettingsLayout[], gUsedSlotLayout[], gBlankSlotLayout[],
    gC1FCLayout[], gC724Layout[], gUndoButtonLayout[], gPlaybackLayout[], gTrackPickerLayout[],
    gVolumePickerLayout[], gPanPickerLayout[], gArrangementLayout[];

#define WORD(table, offset) (*(u32 *)((u32)(table) + (offset)))
/* Table entry `entry`: the function and the adjustment. */
#define FUNCTION(entry) WORD(gArrangementCallbacks, (entry) * 8)
#define ADJUSTMENT(entry) WORD(gArrangementCallbacks, (entry) * 8 + 4)
/* The press callback of a widget's layout record (64 bytes a record). */
#define PRESS_FUNCTION(layout, widget) WORD(layout, (widget) * 0x40 + 0x18)
#define PRESS_ADJUSTMENT(layout, widget) WORD(layout, (widget) * 0x40 + 0x1c)
/* The callbacks run on the scene's control at 0x38: the (doubled)
 * adjustment of a stored copy is lowered by 2 * 0x38. */
#define THIS_ADJUST 0x70
/* Gives a widget callback `entry` as its press handler. */
#define SET_PRESS(layout, widget, entry)                                                           \
    do {                                                                                           \
        u32 adjustment = ADJUSTMENT(entry);                                                        \
        PRESS_FUNCTION(layout, widget) = FUNCTION(entry);                                          \
        PRESS_ADJUSTMENT(layout, widget) = adjustment - THIS_ADJUST;                               \
    } while (0)
/* The bars, gArrangementLayout widgets 25-48, all select themselves
 * (SelectArrangementBar), each through a table entry of its own. */

/* Static initializer of the arrangement scene's layouts: gives every
 * button its press handler from the callback table. The handler's name
 * follows each entry. Three copies are interleaved, as in the retail code. */
void __sinit_ov018_02207008(void) {
    SET_PRESS(gSongSettingsLayout, 0, 39); /* ShowSoundPanelPrompt */
    SET_PRESS(gSongSettingsLayout, 1, 108); /* ToggleSongOptionButton */
    SET_PRESS(gSongSettingsLayout, 5, 70); /* BeginSoundControlEdit */
    SET_PRESS(gUsedSlotLayout, 0, 18); /* BeginPatternCopySelection */
    SET_PRESS(gUsedSlotLayout, 1, 32); /* SetupPanelPrompt_021ef5b0 */
    SET_PRESS(gUsedSlotLayout, 2, 9); /* OpenArrangementBarMenu */
    SET_PRESS(gBlankSlotLayout, 0, 64); /* BeginSoundSelection */
    SET_PRESS(gBlankSlotLayout, 1, 35); /* OpenArrangementBarMenu */
    /* 34 StartTransitionAndSetCursor_021ef888, 14 ActivateArrangementPanel and
     * 30 HandleArrangementPlayButton */
    u32 function34 = FUNCTION(34);
    u32 adjustment34 = ADJUSTMENT(34);
    u32 function14 = FUNCTION(14);
    u32 adjustment14 = ADJUSTMENT(14);
    SET_PRESS(gC724Layout, 0, 40); /* InitSoundControlPositionAndHide */
    SET_PRESS(gC724Layout, 1, 16); /* ChooseSoundPanelPosition */
    SET_PRESS(gPlaybackLayout, 0, 19); /* HandleArrangementStopButton */
    PRESS_FUNCTION(gC1FCLayout, 0) = function34;
    u32 function30 = FUNCTION(30);
    u32 adjustment30 = ADJUSTMENT(30);
    PRESS_ADJUSTMENT(gC1FCLayout, 0) = adjustment34 - THIS_ADJUST;
    PRESS_FUNCTION(gC1FCLayout, 1) = function14;
    PRESS_FUNCTION(gPlaybackLayout, 1) = function30;
    PRESS_ADJUSTMENT(gC1FCLayout, 1) = adjustment14 - THIS_ADJUST;
    PRESS_ADJUSTMENT(gPlaybackLayout, 1) = adjustment30 - THIS_ADJUST;
    SET_PRESS(gPlaybackLayout, 2, 24); /* TogglePlayButton */
    SET_PRESS(gUndoButtonLayout, 0, 6); /* AnimateArrangementUndoButton */
    SET_PRESS(gUndoButtonLayout, 1, 8); /* OpenSoundControlSelectionPrompt_021f1c64 */
    SET_PRESS(gArrangementLayout, 24, 25); /* GrabArrangementEndMarker */
    SET_PRESS(gArrangementLayout, 25, 23);
    SET_PRESS(gArrangementLayout, 26, 2);
    SET_PRESS(gArrangementLayout, 27, 57);
    SET_PRESS(gArrangementLayout, 28, 4);
    SET_PRESS(gArrangementLayout, 29, 10);
    SET_PRESS(gArrangementLayout, 30, 26);
    SET_PRESS(gArrangementLayout, 31, 5);
    SET_PRESS(gArrangementLayout, 32, 58);
    SET_PRESS(gArrangementLayout, 33, 77);
    SET_PRESS(gArrangementLayout, 34, 1);
    SET_PRESS(gArrangementLayout, 35, 91);
    SET_PRESS(gArrangementLayout, 36, 11);
    SET_PRESS(gArrangementLayout, 37, 3);
    SET_PRESS(gArrangementLayout, 38, 0);
    SET_PRESS(gArrangementLayout, 39, 118);
    SET_PRESS(gArrangementLayout, 40, 117);
    SET_PRESS(gArrangementLayout, 41, 116);
    SET_PRESS(gArrangementLayout, 42, 115);
    SET_PRESS(gArrangementLayout, 43, 114);
    SET_PRESS(gArrangementLayout, 44, 113);
    SET_PRESS(gArrangementLayout, 45, 112);
    SET_PRESS(gArrangementLayout, 46, 111);
    SET_PRESS(gArrangementLayout, 47, 110);
    SET_PRESS(gArrangementLayout, 48, 109);
    SET_PRESS(gTrackPickerLayout, 0, 105); /* SelectArrangementPickerTrack */
    SET_PRESS(gTrackPickerLayout, 1, 104); /* SelectArrangementPickerTrack */
    SET_PRESS(gTrackPickerLayout, 2, 103); /* SelectArrangementPickerTrack */
    SET_PRESS(gTrackPickerLayout, 3, 102); /* SelectArrangementPickerTrack */
    SET_PRESS(gTrackPickerLayout, 4, 101); /* SelectArrangementPickerTrack */
    SET_PRESS(gTrackPickerLayout, 6, 100); /* SelectEditorTabAndMoveCursor */
    SET_PRESS(gTrackPickerLayout, 7, 99); /* SelectEditorTabAndMoveCursor */
    SET_PRESS(gTrackPickerLayout, 8, 98); /* SelectEditorTabAndMoveCursor */
    SET_PRESS(gVolumePickerLayout, 0, 96); /* SelectArrangementVolumeOption */
    SET_PRESS(gVolumePickerLayout, 1, 95); /* SelectArrangementVolumeOption */
    SET_PRESS(gVolumePickerLayout, 2, 94); /* SelectArrangementVolumeOption */
    SET_PRESS(gVolumePickerLayout, 3, 93); /* SelectArrangementVolumeOption */
    SET_PRESS(gVolumePickerLayout, 4, 92); /* SelectArrangementVolumeOption */
    SET_PRESS(gPanPickerLayout, 0, 90); /* SelectPanPickerOption */
    SET_PRESS(gPanPickerLayout, 1, 89); /* SelectPanPickerOption */
    SET_PRESS(gPanPickerLayout, 2, 88); /* SelectPanPickerOption */
    SET_PRESS(gPanPickerLayout, 3, 87); /* SelectPanPickerOption */
    SET_PRESS(gPanPickerLayout, 4, 86); /* SelectPanPickerOption */
}
