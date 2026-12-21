typedef unsigned int u32;
typedef int s32;
typedef signed char s8;
typedef unsigned long long u64;
#include "wwdiy/music_editor.h"

/* target_020b4174 is RuntimeU32Div, which returns the quotient in r0 and the
 * remainder in r1. Declaring it as returning both and taking the high word
 * gives value % divisor with the same call; `%` by a constant compiles to
 * an inline multiply sequence instead of the call. */
extern u64 target_020b4174_pair();
#define REMAINDER(value, divisor) ((u32)((u64)target_020b4174_pair((value), (divisor)) >> 32))

extern s32 gRandom; /* random number state */
s32 NextMicrogameRandomValue(void *);
void LinkCastChildToSelfAndResetPos(SongGeneratorPanel *);
void ShowSongGeneratorMoodQuestion(SongGeneratorPanel *);
void ShowSongGeneratorWorkPage(SongGeneratorPanel *);

/* Advances the generator by the value of option widget randomOptions[2]: 0
 * picks random choices (style 0-5, level 0-2) and shows the third
 * option prompt, 1 shows the first option prompt, anything else hands the
 * parent back (LinkCastChildToSelfAndResetPos). */
void UpdateSongGeneratorState(SongGeneratorPanel *panel) {
    unsigned char step;

    step = panel->randomOptions[2].value;
    switch (step) {
    case 0:
        panel->style = (s8) REMAINDER(NextMicrogameRandomValue(&gRandom), 6);
        panel->level = (s8) REMAINDER(NextMicrogameRandomValue(&gRandom), 3);
        ShowSongGeneratorWorkPage(panel);
        return;
    case 1:
        ShowSongGeneratorMoodQuestion(panel);
        return;
    default:
        LinkCastChildToSelfAndResetPos(panel);
        return;
    }
}
