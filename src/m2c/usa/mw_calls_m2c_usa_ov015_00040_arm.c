/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetRuleFrameSizeCategory ov015_021e19c0_usa_m2c
#define GetRuleFrameEntry target_021e1a2c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


void * GetRuleFrameEntry();

u32 GetRuleFrameSizeCategory(void) {
    s16 temp_r0_2;
    s16 temp_r1;
    u32 var_r0;
    void *temp_r0;

    temp_r0 = GetRuleFrameEntry();
    temp_r1 = M2C_FIELD(temp_r0, s16 *, 0x10);
    if ((s32) temp_r1 <= 0x20) {
        if ((s32) M2C_FIELD(temp_r0, s16 *, 0x12) <= 0x20) {
            var_r0 = 0;
        } else {
            var_r0 = 4;
        }
        return var_r0;
    }
    if ((s32) temp_r1 <= 0x30) {
        return 1U;
    }
    temp_r0_2 = M2C_FIELD(temp_r0, s16 *, 0x12);
    if ((s32) temp_r0_2 <= 0x18) {
        return 7U;
    }
    if ((s32) temp_r0_2 <= 0x20) {
        return 5U;
    }
    if ((s32) temp_r0_2 <= 0x28) {
        return 6U;
    }
    if ((s32) temp_r0_2 <= 0x30) {
        return 8U;
    }
    return 2U;
}

