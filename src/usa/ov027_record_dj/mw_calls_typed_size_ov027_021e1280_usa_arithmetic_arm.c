/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRecordDjLevelMeters ov027_021e1280_usa_arithmetic
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/record_dj.h"

s32 SetControlVisibility();

/* Shows the level meters: bar b of a track shows while the track's level
 * (levels >> 12) is at least b. Each level then falls by a quarter.
 * The level is addressed from a byte pointer as in the retail code; nested
 * for loops over meters[track][bar] compile differently. Same code as ov007's
 * UpdateRecordLevelMeters. */
void UpdateRecordDjLevelMeters(RecordDj *dj) {
    s32 decayed;
    s32 piece;
    s32 track;
    s32 bar;
    s32 *level;

    track = 0;
    do {
        level = (s32 *)((u8 *)dj + (track * 4) + RECORD_DJ_LEVELS_OFFSET); /* &dj->levels[track] */
        bar = 0;
        do {
            piece = bar + (track * RECORD_DJ_LEVEL_BARS);
            if (bar < ((*level >> 0xC) + 1)) {
                SetControlVisibility(&dj->meters[0][0] + piece, 1);
            } else {
                SetControlVisibility(&dj->meters[0][0] + piece, 0);
            }
            bar += 1;
        } while (bar < RECORD_DJ_LEVEL_BARS);
        track += 1;
        decayed = *level - 0x400;
        *level = decayed;
        if (decayed < 0) {
            *level = 0;
        }
    } while (track < MUSIC_TRACKS);
}
