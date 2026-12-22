#include "wwdiy/record_home.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_lib_c_runtime.h"

typedef unsigned int u32;
typedef unsigned long long u64;
/* The high word of a 64-bit result: the second register a runtime
 * division returns, the remainder. */
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

extern int gRandom;
/* A play time counter (frames) at +0x18; layout unknown. */
extern SaveManagerHigh gSaveManagerHigh;
/* _s32_div_f and RuntimeU32Div (0x020b4174) declared to return both
 * registers: quotient and remainder. */
extern u64 target_020b3f68_pair();
extern u64 target_020b4174_pair();
int GetRecordPreviewSeconds();

/* Shows the time played (GetRecordPreviewSeconds, in seconds) as minutes,
 * tens and seconds on timeDigits[0-2]; an empty song (pattern_count 0)
 * shows blanks. */
void ShowRecordPlaybackTime(RecordHome *home) {
    short seconds;
    int time;
    int duration;

    time = GetRecordPreviewSeconds();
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
    if (*(u32 *)((unsigned char *)&gGameApp + 0x18) <= RECORD_HOME_BREAK_TIME) {
        return RECORD_HOME_MSG_SAVING;
    }
    return SECOND_REG(target_020b4174_pair(NextMicrogameRandomValue(&gRandom), RECORD_HOME_BREAK_MESSAGES))
        + RECORD_HOME_MSG_FIRST_BREAK;
}
