/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetPoolEntryInfo main_0201aaec_usa_m2c_records_members_sweep_sp2p4_natural
#define SetIrqDisableBit target_02094b80
#define GetPoolElement target_0201aa14
#define DisableIrq target_02094b6c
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

struct Data_GetPoolElement_arg0 {
    u8 padding_0[12];
    u32 field_c;
    u8 padding_10[8];
    u32 field_18;
    u32 field_1c;
};
struct Data_GetPoolEntryInfo_arg0 {
    u8 padding_0[16];
    u8 * field_10;
    u32 * field_14;
    u32 field_18;
    u8 padding_1c[8];
    u32 field_24;
};
struct Data_GetPoolEntryInfo_arg1 {
    u8 field_0;
    u8 padding_1[3];
    u32 field_4;
    u32 field_8;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
s32 GetPoolElement(struct Data_GetPoolElement_arg0 *, u32);
s32 DisableIrq(void);
s32 SetIrqDisableBit(s32);

s32 GetPoolEntryInfo(struct Data_GetPoolEntryInfo_arg0 *arg0, struct Data_GetPoolEntryInfo_arg1 *arg1) {
    s32 temp_r0;
    u32 temp_r6;

    temp_r0 = DisableIrq();
    temp_r6 = arg0->field_24;
    if (temp_r6 >= (u32) arg0->field_18) {
        SetIrqDisableBit(temp_r0);
        return 0;
    }
    arg1->field_0 = arg0->field_10[temp_r6];
    arg1->field_4 = (u32) GetPoolElement((struct Data_GetPoolElement_arg0 *) arg0, temp_r6);
    arg1->field_8 = arg0->field_14[temp_r6];
    SetIrqDisableBit(temp_r0);
    return 1;
}

