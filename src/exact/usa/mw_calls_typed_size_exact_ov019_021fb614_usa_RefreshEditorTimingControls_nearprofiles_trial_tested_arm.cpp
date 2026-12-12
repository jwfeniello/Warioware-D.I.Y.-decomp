/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorRangeControls ov019_021fb614_usa_RefreshEditorTimingControls_v0
#define SetEntryAnimation target_02011960
#define UpdateEditorTimelineCounter target_021fb778
#define Abs_020a7c48 target_020a7c48
#define gSaveManager target_021a2d24
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
void SetEntryAnimation(EditorControl *, int, int),
    UpdateEditorTimelineCounter(MicrogameEditor *, EditorControl *cursor, EditorPanel *counter, int time);
int Abs_020a7c48(int);
/* data_021a2d24 + 0x28B2C is CurrentGame (021cb850), the game being
 * edited; the relocation names 021a2d24. */
extern u8 gSaveManager[];
}

#define EDITED_GAME (*(u8 **)(gSaveManager + 0x28b2c))
#define LONG_GAME() (EDITED_GAME[GAME_LENGTH_SETTING])
/* EditorControl.inputFlags bit 0 (CONTROL_ENABLED) as a bit-field, as the
 * retail code writes it. */
struct EnabledBit {
  u8 enabled : 1;
};

/* Refreshes the timeline controls for the game length (GAME_LENGTH_SETTING,
 * 1 for a long game): timeControls (probably the single time picker) and
 * timeRangeControls (probably the time range picker) get animation 1 for a
 * long game, 0 for a short one, and their [2] an originX of 3 or 0. Puts
 * the counters on the timeline: timeControls[4] with timeCounter at
 * areaLeft, timeRangeControls[4] with rangeStartCounter at areaLeft and
 * timeRangeControls[5] with rangeEndCounter at areaRight. rangeEndCounter accepts
 * touches only while the range is at least 14 (long game) or 7 long,
 * probably so the two counters do not overlap. */
extern "C" void RefreshEditorRangeControls(MicrogameEditor *editor)
{
    int isLong = LONG_GAME() == 1;
    SetEntryAnimation(&editor->timeControls[2], 0, isLong);
    SetEntryAnimation(&editor->timeControls[0], 0, isLong);
    if (LONG_GAME() == 1) {
        editor->timeControls[2].originX = 3;
        editor->timeRangeControls[2].originX = 3;
    } else {
        editor->timeControls[2].originX = 0;
        editor->timeRangeControls[2].originX = 0;
    }
    SetEntryAnimation(&editor->timeRangeControls[2], 0, isLong);
    SetEntryAnimation(&editor->timeRangeControls[0], 0, isLong);
    UpdateEditorTimelineCounter(editor, &editor->timeControls[4], &editor->timeCounter, editor->areaLeft);
    UpdateEditorTimelineCounter(editor, &editor->timeRangeControls[4], &editor->rangeStartCounter, editor->areaLeft);
    UpdateEditorTimelineCounter(editor, &editor->timeRangeControls[5], &editor->rangeEndCounter, editor->areaRight);
    if (LONG_GAME() == 1) {
        ((EnabledBit *)&editor->rangeEndCounter.inputFlags)->enabled =
            Abs_020a7c48(editor->areaLeft - editor->areaRight) >= 14;
    } else {
        ((EnabledBit *)&editor->rangeEndCounter.inputFlags)->enabled =
            Abs_020a7c48(editor->areaLeft - editor->areaRight) >= 7;
    }
}
