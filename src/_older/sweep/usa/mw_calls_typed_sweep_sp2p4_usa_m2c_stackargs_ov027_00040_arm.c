/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RotateRecordDjDisc ov027_021e11bc_usa_m2c_stackargs_sweep_sp2p4_byte
#define _s32_div_f target_020b3f68
#define UpdateSpriteImageMatrix target_0200a90c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
#include "wwdiy/record_dj.h"
/* The second word of a 64-bit result: r1. */
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

/* _s32_div_f declared as returning a 64-bit value, to read the remainder
 * it returns in r1. */
extern u64 target_020b3f68_pair();
s32 _s32_div_f(s32, s32);
void UpdateSpriteImageMatrix(void *);

/* Turns the disc to the playback position: one turn per pattern
 * ((position % MUSIC_PATTERN_TIME) * 256 / MUSIC_PATTERN_TIME, in 256ths of
 * a turn), and applies the rotation to its image. The same function as the
 * _abi source. */
void RotateRecordDjDisc(RecordDj *dj) {
    s32 angle;

    angle = _s32_div_f(SECOND_REG(target_020b3f68_pair(dj->timing.position, MUSIC_PATTERN_TIME)) << 8, MUSIC_PATTERN_TIME);
    if (angle < 0) {
        angle += 0x100;
    }
    dj->controls[RECORD_DJ_DISC].rotation = (s16) (angle << 8);
    UpdateSpriteImageMatrix(dj->controls[RECORD_DJ_DISC].image);
}
