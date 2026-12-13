/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowRecordPlaybackTime ov013_021e1e60_usa_m2c_abi_sweep_sp2p4_natural
#define PickSavingMessage ov013_021e20ac_usa_m2c_abi_sweep_sp2p4_natural
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
#define ComputeTimedDuration target_021e1f3c
#define gRandom target_01ffe200
#define gSaveManagerHigh target_021cad24
#define NextMicrogameRandomValue target_01ff8024
/* NAMES END */
#include "wwdiy/record_home.h"

typedef unsigned int u32;
typedef unsigned long long u64;
/* The high word of a 64-bit result: the second register a runtime
 * division returns, the remainder. */
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

int SetSpriteAnimationIndex();
extern int gRandom;
/* A play time counter (frames) at +0x18; layout unknown. */
extern int target_021a2cd4;
extern SaveManagerHigh gSaveManagerHigh;
/* _s32_div_f and RuntimeU32Div (0x020b4174) declared to return both
 * registers: quotient and remainder. */
extern u64 target_020b3f68_pair();
extern u64 target_020b4174_pair();
int NextMicrogameRandomValue();
int ComputeTimedDuration();
unsigned short _s32_div_f();

/* Shows the time played (ComputeTimedDuration, in seconds) as minutes,
 * tens and seconds on timeDigits[0-2]; an empty song (pattern_count 0)
 * shows blanks. */
void ShowRecordPlaybackTime(RecordHome *home) {
    short seconds;
    int time;
    int duration;

    time = ComputeTimedDuration();
    duration = time;
    if ((unsigned char)((RecordFile *)gSaveManagerHigh.writeRecord)->song.pattern_count == 0) {
        SetSpriteAnimationIndex(home->timeDigits[HOME_TIME_ELAPSED].image, HOME_DIGIT_BLANK);
        SetSpriteAnimationIndex(home->timeDigits[HOME_TIME_ELAPSED + 1].image, HOME_DIGIT_BLANK);
        SetSpriteAnimationIndex(home->timeDigits[HOME_TIME_ELAPSED + 2].image, HOME_DIGIT_BLANK);
        return;
    }
    SetSpriteAnimationIndex(home->timeDigits[HOME_TIME_ELAPSED].image,
                            (short)((short)_s32_div_f(time, 60) + HOME_DIGIT_ANIMATION));
    seconds = (short)SECOND_REG(target_020b3f68_pair(duration, 60));
    SetSpriteAnimationIndex(home->timeDigits[HOME_TIME_ELAPSED + 1].image,
                            (short)(_s32_div_f((int)seconds, 10) + HOME_DIGIT_ANIMATION));
    SetSpriteAnimationIndex(home->timeDigits[HOME_TIME_ELAPSED + 2].image,
                            (short)(SECOND_REG(target_020b3f68_pair((int)seconds, 10)) + HOME_DIGIT_ANIMATION));
}

/* The message of the saving window: "Saving record!" (bank 0), or once
 * the play time counter passed half an hour, one of the three break
 * reminders at random. */
int PickSavingMessage(void) {
    if (*(u32 *)((unsigned char *)&target_021a2cd4 + 0x18) <= RECORD_HOME_BREAK_TIME) {
        return RECORD_HOME_MSG_SAVING;
    }
    return SECOND_REG(target_020b4174_pair(NextMicrogameRandomValue(&gRandom), RECORD_HOME_BREAK_MESSAGES))
        + RECORD_HOME_MSG_FIRST_BREAK;
}
