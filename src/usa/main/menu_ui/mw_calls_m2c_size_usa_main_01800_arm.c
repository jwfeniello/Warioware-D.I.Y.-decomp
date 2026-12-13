/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleControlTouchDrag main_020403e4_usa_m2c
#define RefreshShopButtons main_020402d4_usa_m2c
#define MoveShelfSprite9534ToTouch target_02040520
#define ClampInt_0203e654 target_0203e654
#define SeekControlAnimationToEnd target_0200e360
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SeekControlAnimationToEnd();
 ClampInt_0203e654();
s32 MoveShelfSprite9534ToTouch();
s32 _s32_div_f();

s32 HandleControlTouchDrag(void *arg0, s16 arg1, s16 arg2) {
    s32 sp4;
    s32 sp0;
    s32 temp_ip;
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;

    temp_r3 = arg1 + 0x121;
    sp4 = (s32) (temp_r3 + ((u32) (temp_r3 >> 4) >> 0x1B)) >> 5;
    temp_r0 = _s32_div_f(arg2 + 0x115, 0x22);
    sp0 = temp_r0;
    temp_ip = sp4 - 0xA;
    if (temp_ip < 0) {
        if (MoveShelfSprite9534ToTouch(arg0) != 0) {
            var_r0_4 = M2C_FIELD(arg0, s32 *, 0x9998) * 0x12;
        } else {
            var_r0_4 = -1;
        }
        return var_r0_4;
    }
    if (temp_ip > 5) {
        if (MoveShelfSprite9534ToTouch(arg0) != 0) {
            var_r0_3 = M2C_FIELD(arg0, s32 *, 0x9998) * 0x12;
        } else {
            var_r0_3 = -1;
        }
        return var_r0_3;
    }
    temp_r3_2 = temp_r0 - 0xA;
    if (temp_r3_2 < 0) {
        if (MoveShelfSprite9534ToTouch(arg0) != 0) {
            var_r0_2 = M2C_FIELD(arg0, s32 *, 0x9998) * 0x12;
        } else {
            var_r0_2 = -1;
        }
        return var_r0_2;
    }
    if (temp_r3_2 > 2) {
        if (MoveShelfSprite9534ToTouch(arg0) != 0) {
            var_r0 = M2C_FIELD(arg0, s32 *, 0x9998) * 0x12;
        } else {
            var_r0 = -1;
        }
        return var_r0;
    }
    sp4 = temp_ip;
    sp0 = temp_r3_2;
    ClampInt_0203e654(&sp4, 0, 5);
    ClampInt_0203e654(&sp0, 0, 2);
    return (sp0 * 6) + ((M2C_FIELD(arg0, s32 *, 0x998C) * 0x12) + sp4);
}

void RefreshShopButtons(s32 arg0) {
    s32 var_r6;

    var_r6 = 0;
    do {
        SeekControlAnimationToEnd((var_r6 * 0x174) + (arg0 + 0xE8));
        var_r6 += 1;
    } while (var_r6 < 0x5B);
}

