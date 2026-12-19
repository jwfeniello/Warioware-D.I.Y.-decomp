/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowNumberSprites ov004_021e4eb4_usa_call_result
#define _s32_div_f target_020b3f68
#define ShowButtonStateAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;
/* The second register of a 64-bit result: _s32_div_f returns the
 * quotient in r0 and the remainder in r1. */
#define SECOND_REG(v) ((u32)((u64)(v) >> 32))
/* Two consecutive 0x170-byte sprites: the tens and the units digit. */
struct DigitSprites { u32 tens; u8 padding[0x16c]; u32 units; };
extern u64 target_020b3f68_pair(s32, s32);   /* _s32_div_f seen as returning both registers */
extern s32 _s32_div_f(s32, s32);
extern void ShowButtonStateAndPlaySound(void *, u32 *, u8, s32, s32);

#define DIGIT_SET_B 0xA            /* animations 10-19: the second digit set */

/* Shows `value` with digit sprites (animation = digit): `digits` 0 shows
 * value % 10 on the first sprite, 1 shows the tens on the first and the
 * units on the second. `style` 0 uses the second digit set (animations
 * 10-19). */
void ShowNumberSprites(void *scene, struct DigitSprites *sprites, u16 value, s32 digits, u8 style) {
    s32 last;
    s32 digit;
    s32 tens;
    s32 units;
    s32 offset;

    offset = 0;
    if (style == 0) {
        offset = DIGIT_SET_B;
    }
    switch (digits) {
    case 0:
        digit = SECOND_REG(target_020b3f68_pair((s32) value, 0xA)); digit += offset;
        last = 0;
        ShowButtonStateAndPlaySound(scene, &sprites->tens, 0U, digit, last);
        return;
    case 1:
        tens = _s32_div_f((s32)value,10);tens += offset;
        last = 0;
        ShowButtonStateAndPlaySound(scene, &sprites->tens, 0U, tens, last);
        units = SECOND_REG(target_020b3f68_pair((s32) value, 0xA)); units += offset;
        last = 0;
        ShowButtonStateAndPlaySound(scene, &sprites->units, 0U, units, last);
        return;
    }
}
