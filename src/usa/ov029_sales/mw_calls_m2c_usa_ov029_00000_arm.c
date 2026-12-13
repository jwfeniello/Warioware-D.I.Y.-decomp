/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeMusicScore ov029_021f2bf8_usa_m2c
#define ClampS8_021f2a70 ov029_021f2a70_usa_m2c
#define HwDivide64ThenConvert target_0208f6d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/shop.h"

 HwDivide64ThenConvert();

/* The music score of `game`, 20.12 (0-1.0): the share of one hour
 * (SHOP_RATING_MUSIC_FRAMES) spent in editFrames[1]. The result of HwDivide64ThenConvert is returned in r0
 * without a return statement, as the matched code was compiled. */
void ComputeMusicScore(ShopRatedGame *game) {
    u32 frames;

    frames = game->editFrames[SHOP_RATING_MUSIC];
    if (frames >= 0x34BC0U) { /* SHOP_RATING_MUSIC_FRAMES */
        frames = 0x34BC0;
    }
    if ((s32) frames > 0x34BC0) {
        frames = 0x34BC0;
    }
    HwDivide64ThenConvert((s32) frames, SHOP_RATING_MUSIC_FRAMES);
}

/* Clamps the byte at `value` to min-max. */
void ClampS8_021f2a70(s8 *value, s32 min, s32 max) {
    if ((s32) *value < min) {
        *value = (s8) min;
    }
    if ((s32) *value > max) {
        *value = (s8) max;
    }
}
