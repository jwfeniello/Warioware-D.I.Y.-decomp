/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionNumberDisplayByDigits ov002_021eae08_usa_call_order
#define SetControlVisibility target_0200ea20
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern int SetControlVisibility();
extern int _s32_div_f();

/* Places `sprite` just left of a right-aligned number of `value` (digits
 * 8 pixels apart, the last at x 40; -1 counts as one digit, 0 as none)
 * and shows it. The scene and the arguments after `value` are not used. */
void PositionNumberDisplayByDigits(unsigned int scene, MenuSprite *sprite, int value, unsigned int a3, unsigned int a4, unsigned int a5, unsigned int a6, unsigned int a7)
{
    unsigned int digits;
    unsigned long long quotient;

    if (sprite)
        goto start;
    return;
start:
    digits = 0;
    if (value != -0x1)
    {
        for (; 0 < value; digits += 1)
        {
            quotient = _s32_div_f(value, 10);
            value = quotient;
        }
    }
    else
    {
        digits = 1;
    }
    sprite->x = 40 - (digits - 1) * 8;
    SetControlVisibility(sprite, 1);
    return;
}
