/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRecordLevelMeters ov007_021e3020_usa_arithmetic
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/record_player.h"

s32 SetControlVisibility();

/* Shows the level meters: bar b of a track shows while the track's level
 * (levels >> 12) is at least b. Each level then falls by a quarter.
 * The level is addressed from a byte pointer as in the retail code; nested
 * for loops over meters[track][bar] compile differently. */
void UpdateRecordLevelMeters(RecordPlayer *player) {
    s32 decayed;
    s32 piece;
    s32 track;
    s32 bar;
    s32 *level;

    track = 0;
    do {
        level = (s32 *)((u8 *)player + (track * 4) + RECORD_PLAYER_LEVELS_OFFSET); /* &player->levels[track] */
        bar = 0;
        do {
            piece = bar + (track * RECORD_LEVEL_BARS);
            if (bar < ((*level >> 0xC) + 1)) {
                SetControlVisibility(&player->meters[0][0] + piece, 1);
            } else {
                SetControlVisibility(&player->meters[0][0] + piece, 0);
            }
            bar += 1;
        } while (bar < RECORD_LEVEL_BARS);
        track += 1;
        decayed = *level - 0x400;
        *level = decayed;
        if (decayed < 0) {
            *level = 0;
        }
    } while (track < MUSIC_TRACKS);
}
