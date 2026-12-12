/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMicrogameObjectAnimations itcm_01ffc1a8_usa_variable_lifetimes
#define GetObjectAnimationByte15 target_020310a4
#define GetObjectAnimationByte16 target_02031458
#define _s32_div_f target_020b3f68
#define RuntimeU32Div target_020b4174
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

extern M2C_UNK target_020b7d3c;
extern u64 target_020b4174_pair();
s32 GetObjectAnimationByte15(s32, s32, s32);
s32 GetObjectAnimationByte16(s32, s32, s32);
s32 _s32_div_f(s32, s32);
s32 RuntimeU32Div(s32, s32);

void UpdateMicrogameObjectAnimations(void **arg0, s32 arg1) {
    s32 var_r6;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r7;
    s32 temp_r8;
    s32 var_r0;
    s32 temp_r0;

    var_r6 = 0;
    do {
        temp_r8 = (var_r6 * 0x2A14) + (s32) arg0;
        if ((M2C_FIELD(temp_r8, u8 *, 0x50) != 0) && (M2C_FIELD(temp_r8, s8 *, 0x56) = 0, temp_r0 = M2C_FIELD(temp_r8, s32 *, 0xA8), (temp_r0 != 0))) {
            if ((temp_r0 != 1) && (temp_r0 != 2)) {

            } else {
                temp_r7 = GetObjectAnimationByte16((s32) *arg0, var_r6, M2C_FIELD(temp_r8, s32 *, 0xA4));
                var_r0 = GetObjectAnimationByte15((s32) *arg0, var_r6, M2C_FIELD(temp_r8, s32 *, 0xA4));
                temp_r1 = M2C_FIELD(temp_r8, s32 *, 0xAC);
                if (temp_r1 != -1) {
                    var_r0 = temp_r1;
                }
                temp_r1_2 = *(u32 *)((u8 *)&target_020b7d3c + ((var_r0 * 4)));
                temp_r0_2 = M2C_FIELD(temp_r8, s32 *, 0xB4);
                if (M2C_FIELD(temp_r8, s32 *, 0xA8) == 1) {
                    temp_r0_3 = _s32_div_f(temp_r0_2, temp_r1_2);
                    M2C_FIELD(temp_r8, s32 *, 0xB0) = temp_r0_3;
                    if (temp_r0_3 >= temp_r7) {
                        if ((temp_r7 >= 2) && (M2C_FIELD(temp_r8, u8 *, 0x55) == 0)) {
                            M2C_FIELD(temp_r8, u8 *, 0x55) = 1U;
                            M2C_FIELD(temp_r8, s8 *, 0x56) = 1;
                        }
                        M2C_FIELD(temp_r8, s32 *, 0xB0) = (s32) (temp_r7 - 1);
                    }
                } else {
                    M2C_FIELD(temp_r8, s32 *, 0xB0) = SECOND_REG(target_020b4174_pair(RuntimeU32Div(temp_r0_2, temp_r1_2), temp_r7));
                }
                M2C_FIELD(temp_r8, s32 *, 0xB4) = (s32) (M2C_FIELD(temp_r8, s32 *, 0xB4) + arg1);
            }
        }
        var_r6 += 1;
    } while (var_r6 < 0xF);
}
