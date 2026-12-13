/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRecordLevelMeters ov007_021e3020_usa_arithmetic
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/record_player.h"

M2C_UNK SetControlVisibility();

/* Shows the level meters: bar b of a track shows while the track's level
 * (levels >> 12) is at least b. Each level then falls by a quarter.
 * The loops keep the shape of the retail code (a goto for the inner loop,
 * the level addressed from a byte pointer); nested for loops over meters[track][bar]
 * compile differently. */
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
loop_2:
        piece = bar + (track * RECORD_LEVEL_BARS);
        if (bar < (s32) ((*level >> 0xC) + 1)) {
            SetControlVisibility(&player->meters[0][0] + piece, 1);
        } else {
            SetControlVisibility(&player->meters[0][0] + piece, 0);
        }
        bar += 1;
        if (bar < RECORD_LEVEL_BARS) {
            goto loop_2;
        }
        track += 1;
        decayed = *level - 0x400;
        *level = decayed;
        if (decayed < 0) {
            *level = 0;
        }
    } while (track < MUSIC_TRACKS);
}
