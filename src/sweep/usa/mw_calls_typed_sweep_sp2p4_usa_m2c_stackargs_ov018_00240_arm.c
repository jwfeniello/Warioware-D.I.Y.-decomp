/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSongLengthTimeDigits ov018_021f38f0_usa_m2c_stackargs_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
#define gMusicSong target_021a2c1c
#define GetSongLengthSeconds target_02031e90
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;
#include "wwdiy/music_editor.h"
/* _s32_div_f returns the quotient in r0 and the remainder in r1;
 * target_020b3f68_pair is that function declared to return both registers,
 * and REMAINDER takes the high word. `%` by a constant compiles to an inline
 * multiply sequence instead of the call. */
#define REMAINDER(value, divisor) ((u32)((u64)target_020b3f68_pair((value), (divisor)) >> 32))

extern u64 target_020b3f68_pair();
extern MusicSong *gMusicSong;
s32 _s32_div_f(s32, s32);
u8 GetSongLengthSeconds(MusicSong *);
void SetSpriteAnimationIndex(void *, s16);

#define DIGIT_0 0x185     /* animation of digit 0; 1-9 follow */
#define DIGIT_BLANK 0x18F

/* Shows the song's length as m:ss with digit sprites timeDigits[3]-[5],
 * from GetSongLengthSeconds, which probably returns the length in
 * seconds. All three are blank when the song has no patterns. */
void UpdateSongLengthTimeDigits(ArrangementScene *scene) {
    s32 remainder;
    u8 seconds;

    seconds = GetSongLengthSeconds(gMusicSong);
    if ((u8)gMusicSong->pattern_count == 0) {
        SetSpriteAnimationIndex(scene->timeDigits[3].image, DIGIT_BLANK);
        SetSpriteAnimationIndex(scene->timeDigits[4].image, DIGIT_BLANK);
        SetSpriteAnimationIndex(scene->timeDigits[5].image, DIGIT_BLANK);
        return;
    }
    SetSpriteAnimationIndex(scene->timeDigits[3].image, (s16) (_s32_div_f((s32) seconds, 60) + DIGIT_0));
    remainder = REMAINDER((s32) seconds, 60);
    SetSpriteAnimationIndex(scene->timeDigits[4].image, (s16) (_s32_div_f(remainder, 10) + DIGIT_0));
    SetSpriteAnimationIndex(scene->timeDigits[5].image, (s16) (REMAINDER(remainder, 10) + DIGIT_0));
}
