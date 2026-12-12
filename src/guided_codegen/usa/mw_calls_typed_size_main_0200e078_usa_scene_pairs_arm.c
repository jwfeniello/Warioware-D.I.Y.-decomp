/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InterpolateScenePair main_0200e078_usa_scene_pairs
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 _s32_div_f(s32, s32);

s32 InterpolateScenePair(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_r0;
    s32 temp_r2_2;
    s32 temp_r4_3;
    s32 temp_r5;
    s32 temp_r6;
    s32 var_r0;
    s32 var_r0_2;
    u16 temp_r1;
    u16 temp_r1_2;
    u16 temp_r3;
    u16 temp_r3_2;
    u16 temp_r4;
    u16 temp_r4_2;
    u16 temp_r6_2;
    u16 temp_r7;
    u32 temp_r2;

    temp_r2 = (u32) (M2C_FIELD(arg0, u8 *, 0x20) << 0x1D) >> 0x1D;
    switch (temp_r2) {
    case 0:
        return 0;
    case 1:
        temp_r3 = M2C_FIELD(arg0, u16 *, 0x1A);
        if (arg1 < (s32) (0 - temp_r3)) {
            return 0;
        }
        if (arg1 >= (s32) temp_r3) {
            return 0;
        }
        temp_r1 = M2C_FIELD(arg0, u16 *, 0x1C);
        if (arg2 < (s32) (0 - temp_r1)) {
            return 0;
        }
        if (arg2 >= (s32) temp_r1) {
            return 0;
        }
        
        break;
    case 2:
        temp_r2_2 = (arg1 * 2) + 1;
        temp_r7 = M2C_FIELD(arg0, u16 *, 0x1A);
        temp_r4 = M2C_FIELD(arg0, u16 *, 0x1C);
        temp_r6 = (arg2 * 2) + 1;
        temp_r5 = _s32_div_f(_s32_div_f(temp_r2_2 * (temp_r2_2 << 0xC), (s32) temp_r7), (s32) temp_r7);
        temp_r0 = _s32_div_f(_s32_div_f(temp_r6 * (temp_r6 << 0xC), (s32) temp_r4), (s32) temp_r4);
        if ((s32) (temp_r5 / 4 + temp_r0 / 4) <= 0x1000) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    case 3:
        temp_r3_2 = M2C_FIELD(arg0, u16 *, 0x1A);
        if (arg1 < (s32) (0 - temp_r3_2)) {
            return 0;
        }
        if (arg1 > (s32) temp_r3_2) {
            return 0;
        }
        temp_r1_2 = M2C_FIELD(arg0, u16 *, 0x1C);
        if (arg2 < (s32) (0 - temp_r1_2)) {
            return 0;
        }
        if (arg2 > (s32) temp_r1_2) {
            return 0;
        }
        
        break;
    case 4:
        temp_r6_2 = M2C_FIELD(arg0, u16 *, 0x1C);
        temp_r4_2 = M2C_FIELD(arg0, u16 *, 0x1A);
        temp_r4_3 = _s32_div_f(_s32_div_f(arg1 * (arg1 << 0xC), (s32) temp_r4_2), (s32) temp_r4_2);
        if ((s32) (temp_r4_3 + _s32_div_f(_s32_div_f(arg2 * (arg2 << 0xC), (s32) temp_r6_2), (s32) temp_r6_2)) <= 0x1000) {
            var_r0_2 = 1;
        } else {
            var_r0_2 = 0;
        }
        return var_r0_2;
    default:
        break;
    }
    return 1;
}
