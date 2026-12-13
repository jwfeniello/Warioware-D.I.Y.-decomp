/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowRecordSongLength ov013_021e1f64_usa_linear_guards
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
#define GetSongLengthSeconds target_02031e90
/* NAMES END */
/* Compared as unsigned words, as the matched source did. */
#define PATTERN_COUNT_IS_ZERO(count) ((u32)(count) == (u32)(0))
#include "wwdiy/record_home.h"

typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;

extern u32 GetSongLengthSeconds(u32);
/* Declared to return both registers: quotient (low word) and remainder
 * (high word). */
extern u64 _s32_div_f(u32, u32);
/* Read through its address as an integer, as the matched source did. */
extern RecordFile *gSaveWriteRecord[];
extern void SetSpriteAnimationIndex(u32, u32);

#define QUOTIENT(result) ((u32)(result))
#define REMAINDER(result) ((u32)((u64)(result) >> 32))
/* A digit's animation, as a halfword. */
#define DIGIT(value) ((s32)((((value) + HOME_DIGIT_ANIMATION) << 0x10u)) >> 0x10u)

/* Shows the song's length (GetSongLengthSeconds) as minutes, tens and
 * seconds on timeDigits[3-5]; an empty song (pattern_count 0) shows
 * blanks. */
void ShowRecordSongLength(RecordHome *home) {
    RecordFile *record;
    u32 seconds;
    u8 patternCount;
    u64 minutes;
    u64 minutesAndRest;
    u64 tens;
    u64 ones;
    record = *(RecordFile **)((u32)gSaveWriteRecord);
    seconds = GetSongLengthSeconds((u32)&record->song);
    record = *(RecordFile **)((u32)gSaveWriteRecord);
    patternCount = HOME_UBYTE(record->song.pattern_count);
    if (PATTERN_COUNT_IS_ZERO(patternCount)) {
        SetSpriteAnimationIndex((u32)home->timeDigits[HOME_TIME_LENGTH].image, HOME_DIGIT_BLANK);
        SetSpriteAnimationIndex((u32)home->timeDigits[HOME_TIME_LENGTH + 1].image, HOME_DIGIT_BLANK);
        SetSpriteAnimationIndex((u32)home->timeDigits[HOME_TIME_LENGTH + 2].image, HOME_DIGIT_BLANK);
        return;
    }
    minutes = _s32_div_f(seconds, 60);
    SetSpriteAnimationIndex((u32)home->timeDigits[HOME_TIME_LENGTH].image, DIGIT(QUOTIENT(minutes)));
    minutesAndRest = _s32_div_f(seconds, 60);
    tens = _s32_div_f(REMAINDER(minutesAndRest), 10);
    SetSpriteAnimationIndex((u32)home->timeDigits[HOME_TIME_LENGTH + 1].image, DIGIT(QUOTIENT(tens)));
    ones = _s32_div_f(REMAINDER(minutesAndRest), 10);
    SetSpriteAnimationIndex((u32)home->timeDigits[HOME_TIME_LENGTH + 2].image, DIGIT(REMAINDER(ones)));
    return;
}
