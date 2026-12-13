/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideRecordDjDiscLabel ov027_021e1030_usa_point_update
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/record_dj.h"

extern RecordLayout gRecordDjControlLayout[];
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void SetEntryAnimation(void *, s32, s32);

/* Shows that the playback moved to `pattern`: the disc label slides out to
 * the left while the second label, showing the new number, slides onto
 * the disc; when it arrives, RECORD_DJ_CB_LABEL_DONE swaps them back.
 * The layout reads are volatile; plain reads compile differently. */
void SlideRecordDjDiscLabel(RecordDj *dj, s32 pattern) {
    s16 x;
    s16 y;

    x = ((volatile RecordLayout *)gRecordDjControlLayout)[RECORD_DJ_LABEL].x;
    y = ((volatile RecordLayout *)gRecordDjControlLayout)[RECORD_DJ_LABEL].y;
    MoveWidgetToAbsolutePositionAlt(&dj->controls[RECORD_DJ_LABEL], (s16) (x - RECORD_DJ_LABEL_SHIFT), (s32) y,
                                    RECORD_DJ_LABEL_FRAMES, 4);
    MoveWidgetToAbsolutePositionAlt(&dj->controls[RECORD_DJ_NEXT_LABEL], x, (s32) y, RECORD_DJ_LABEL_FRAMES, 4);
    SetEntryAnimation(&dj->controls[RECORD_DJ_NEXT_LABEL], 0, pattern * 2);
    RECORD_DJ_SET_CALLBACK(dj->controls[RECORD_DJ_NEXT_LABEL].done, RECORD_DJ_CB_LABEL_DONE);
}
