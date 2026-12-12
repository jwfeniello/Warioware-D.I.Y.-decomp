/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckFileExistsWhenIdle main_0200604c_usa_m2c_records_members_sweep_sp2p4_natural
#define RetryCardOperation target_020076b4
#define AllocNextFreeSlot target_0208dce0
#define IsIdle target_0208dea0
#define NNS_SndHeapLoadState target_0208dd2c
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

struct Data_CheckFileExistsWhenIdle_arg0 {
    u8 padding_0[872496];
    u32 field_d5030;
    u8 padding_d5034[158];
    u8 field_d50d2;
};
struct Data_RetryCardOperation_arg0 {
    u8 padding_0[4300];
    u32 field_10cc;
};
struct Data_AllocNextFreeSlot_arg0 {
    u32 field_0;
    u8 padding_4[8];
    u16 field_c;
};
struct Data_NNS_SndHeapLoadState_arg0 {
    u32 field_0;
    u8 padding_4[8];
    u16 field_c;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern struct Data_RetryCardOperation_arg0 target_0219f920;
s32 RetryCardOperation(struct Data_RetryCardOperation_arg0 *);
s32 AllocNextFreeSlot(struct Data_AllocNextFreeSlot_arg0 *);
s32 IsIdle(s32, s32);
void NNS_SndHeapLoadState(struct Data_NNS_SndHeapLoadState_arg0 *, s32);

s32 CheckFileExistsWhenIdle(struct Data_CheckFileExistsWhenIdle_arg0 *arg0, s32 arg1) {
    s32 var_r4;

    if (arg0->field_d50d2 != 0) {
        return 0;
    }
    RetryCardOperation(&target_0219f920);
    NNS_SndHeapLoadState((struct Data_NNS_SndHeapLoadState_arg0 *) arg0->field_d5030, 1);
    if (IsIdle(arg1, (s32) arg0->field_d5030) != 0) {
        var_r4 = 1;
    } else {
        var_r4 = 0;
    }
    AllocNextFreeSlot((struct Data_AllocNextFreeSlot_arg0 *) arg0->field_d5030);
    return var_r4;
}

