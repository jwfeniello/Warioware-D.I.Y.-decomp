/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowRecordLength ov007_021e3640_usa_m2c_stackargs_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
#define GetSongLengthSeconds target_02031e90
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;
#include "wwdiy/record_player.h"
/* _s32_div_f returns the quotient in r0 and the remainder in r1;
 * target_020b3f68_pair is the same routine declared to return both, and
 * SECOND_REG takes the remainder. */
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

extern u64 target_020b3f68_pair();
s32 _s32_div_f(s32, s32);
u8 GetSongLengthSeconds(void *);
void SetSpriteAnimationIndex(void *, s16);

/* Shows the loaded record's length as minutes, tens and ones of seconds in
 * the length digits; 0:00 without a record. (A second match of the same
 * routine as the _m2c_abi source.) */
void ShowRecordLength(RecordPlayer *player) {
    RecordFile *record;
    s32 seconds;
    s32 rest;

    record = player->record;
    if (record == 0) {
        SetSpriteAnimationIndex(player->display[RECORD_DISPLAY_LENGTH].image, RECORD_DIGIT_ANIMATION);
        SetSpriteAnimationIndex(player->display[RECORD_DISPLAY_LENGTH + 1].image, RECORD_DIGIT_ANIMATION);
        SetSpriteAnimationIndex(player->display[RECORD_DISPLAY_LENGTH + 2].image, RECORD_DIGIT_ANIMATION);
        return;
    }
    seconds = (s32) GetSongLengthSeconds(&record->song);
    SetSpriteAnimationIndex(player->display[RECORD_DISPLAY_LENGTH].image,
                            (s16) (_s32_div_f(seconds, 60) + RECORD_DIGIT_ANIMATION));
    rest = SECOND_REG(target_020b3f68_pair(seconds, 60));
    SetSpriteAnimationIndex(player->display[RECORD_DISPLAY_LENGTH + 1].image,
                            (s16) (_s32_div_f(rest, 10) + RECORD_DIGIT_ANIMATION));
    SetSpriteAnimationIndex(player->display[RECORD_DISPLAY_LENGTH + 2].image,
                            (s16) (SECOND_REG(target_020b3f68_pair(rest, 10)) + RECORD_DIGIT_ANIMATION));
}
