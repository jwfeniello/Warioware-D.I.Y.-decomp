/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSongGeneratorState ov018_021f8c74_usa_m2c_consensus_abi_sweep_sp2p4_natural
#define NextMicrogameRandomValue target_01ff8024
#define LinkCastChildToSelfAndResetPos target_021f8604
#define ShowSongGeneratorOptionPrompt1 target_021f8d38
#define ShowSongGeneratorOptionPrompt3 target_021f92bc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef signed char s8;
typedef unsigned long long u64;
#include "wwdiy/music_editor.h"

/* target_020b4174 is RuntimeU32Div, which returns the quotient in r0 and the
 * remainder in r1. Declaring it as returning both and taking the high word
 * gives value % divisor with the same call; `%` would call the compiler's
 * own runtime symbol instead. */
extern u64 target_020b4174_pair();
#define REMAINDER(value, divisor) ((u32)((u64)target_020b4174_pair((value), (divisor)) >> 32))

extern s32 target_01ffe200; /* random number state */
s32 NextMicrogameRandomValue(void *);
void LinkCastChildToSelfAndResetPos(SongGeneratorPanel *);
void ShowSongGeneratorOptionPrompt1(SongGeneratorPanel *);
void ShowSongGeneratorOptionPrompt3(SongGeneratorPanel *);

/* Advances the generator by the value of option widget widgets2B4[2]: 0
 * picks random choices (choice350E 0-5, choice350C 0-2) and shows the third
 * option prompt, 1 shows the first option prompt, anything else hands the
 * parent back (LinkCastChildToSelfAndResetPos). */
void UpdateSongGeneratorState(SongGeneratorPanel *panel) {
    unsigned char step;

    step = panel->widgets2B4[2].value;
    switch (step) {
    case 0:
        panel->choice350E = (s8) REMAINDER(NextMicrogameRandomValue(&target_01ffe200), 6);
        panel->choice350C = (s8) REMAINDER(NextMicrogameRandomValue(&target_01ffe200), 3);
        ShowSongGeneratorOptionPrompt3(panel);
        return;
    case 1:
        ShowSongGeneratorOptionPrompt1(panel);
        return;
    default:
        LinkCastChildToSelfAndResetPos(panel);
        return;
    }
}
