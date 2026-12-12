/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRegionPopupButtons ov019_021fc8a0_usa_m2c_records_members_sweep_sp2p4_natural
#define SetAnimationActive target_0200ee2c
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

struct Data_SetAnimationActive_arg0 {
    u8 padding_0[44];
    u8 field_2c;
};
struct Data_func_ov019_021fc8a0_arg0 {
    u8 padding_0[3248];
    u8 field_cb0;
    u8 padding_cb1[174971];
    u8 field_2b82c;
    u8 padding_2b82d[3];
    s16 field_2b830;
    u8 padding_2b832[2];
    s16 field_2b834;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
void SetAnimationActive(struct Data_SetAnimationActive_arg0 *, s32);

void UpdateRegionPopupButtons(struct Data_func_ov019_021fc8a0_arg0 *arg0) {
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x298] + 0x3800), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[8] + 0x3C00), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x178] + 0x3C00), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x2E8] + 0x3C00), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x3B8] + 0x3400), 0);
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x128] + 0x3800), 0);
    if ((((u32) (arg0->field_cb0 << 0x1F) >> 0x1F) == 0) && ((s32) (arg0->field_2b830 + arg0->field_2b834) > 0x80)) {
        if (arg0->field_2b82c != 0) {
            SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x2E8] + 0x3C00), 1);
        } else {
            SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x298] + 0x3800), 1);
        }
        SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x128] + 0x3800), (s32) arg0->field_2b82c);
        return;
    }
    if (arg0->field_2b82c != 0) {
        SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x178] + 0x3C00), 1);
    } else {
        SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x298] + 0x3800), 1);
    }
    SetAnimationActive((struct Data_SetAnimationActive_arg0 *) (&arg0->padding_0[0x3B8] + 0x3400), (s32) arg0->field_2b82c);
}

