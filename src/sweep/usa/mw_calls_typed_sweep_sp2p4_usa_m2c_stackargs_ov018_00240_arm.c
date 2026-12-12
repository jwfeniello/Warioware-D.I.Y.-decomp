/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSongLengthTimeDigits ov018_021f38f0_usa_m2c_stackargs_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
#define gMusicSong target_021a2c1c
#define ComputeRecordTempoValue target_02031e90
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;
#include "wwdiy/music.h"
/* _s32_div_f returns the remainder in r1; target_020b3f68_pair is that
 * function declared to return both registers. */
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

extern u64 target_020b3f68_pair();
extern MusicSong *gMusicSong;
s32 _s32_div_f(s32, s32);
u8 ComputeRecordTempoValue(void *);
void SetSpriteAnimationIndex(void *, s16);

#define DIGIT_0 0x185     /* animation of digit 0; 1-9 follow */
#define DIGIT_BLANK 0x18F

/* Shows the song's length as m:ss with three digit sprites (0x18cc4,
 * 0x18e34, 0x18fa4), from ComputeRecordTempoValue, which probably returns
 * the length in seconds. All three are blank when the song has no patterns. */
void UpdateSongLengthTimeDigits(u8 *scene) {
    s32 remainder;
    u8 seconds;

    seconds = ComputeRecordTempoValue(gMusicSong);
    if ((u8)gMusicSong->pattern_count == 0) {
        SetSpriteAnimationIndex(scene + 0x18CC4, DIGIT_BLANK);
        SetSpriteAnimationIndex(scene + 0x18E34, DIGIT_BLANK);
        SetSpriteAnimationIndex(scene + 0x18FA4, DIGIT_BLANK);
        return;
    }
    SetSpriteAnimationIndex(scene + 0x18CC4, (s16) (_s32_div_f((s32) seconds, 60) + DIGIT_0));
    remainder = SECOND_REG(target_020b3f68_pair((s32) seconds, 60));
    SetSpriteAnimationIndex(scene + 0x18E34, (s16) (_s32_div_f(remainder, 10) + DIGIT_0));
    SetSpriteAnimationIndex(scene + 0x18FA4, (s16) (SECOND_REG(target_020b3f68_pair(remainder, 10)) + DIGIT_0));
}

