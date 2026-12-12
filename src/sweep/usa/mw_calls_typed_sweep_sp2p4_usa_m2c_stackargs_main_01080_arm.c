/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearTransferState main_0202570c_usa_m2c_stackargs_sweep_sp2p4_natural
#define SetWorkerBusyFlagChecked main_020257b8_usa_m2c_stackargs_sweep_sp2p4_natural
#define MemClearWrapper target_02020b8c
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern void **target_021a2b38;
void MemClearWrapper(s32);

void ClearTransferState(s32 arg0, s32 arg1) {
    void *temp_r4;

    temp_r4 = *target_021a2b38;
    if (temp_r4 == NULL) {
        return;
    }
    if (M2C_FIELD(temp_r4, u8 *, 0xFDE) != 0) {
        return;
    }
    if (M2C_FIELD(temp_r4, u8 *, 0xFDD) == 0) {
        return;
    }
    if (temp_r4 == NULL) {
        MemClearWrapper(0x1BDC);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0) == 0) {
        MemClearWrapper(0x1BDD);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0xFDD) == 0) {
        MemClearWrapper(0x1BDE);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0xFDE) != 0) {
        MemClearWrapper(0x1BDF);
    }
    M2C_FIELD(temp_r4, u8 *, 0xFDE) = 1U;
    M2C_FIELD(temp_r4, s32 *, 0xFE0) = arg0;
    M2C_FIELD(temp_r4, s32 *, 0xFE4) = arg1;
}

void SetWorkerBusyFlagChecked(void) {
    void *temp_r4;

    temp_r4 = *target_021a2b38;
    if (temp_r4 == NULL) {
        MemClearWrapper(0x1BF0);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0) == 0) {
        MemClearWrapper(0x1BF1);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0xFE8) == 0) {
        MemClearWrapper(0x1BF2);
    }
    if (M2C_FIELD(temp_r4, u8 *, 0xFE9) != 0) {
        MemClearWrapper(0x1BF3);
    }
    if (temp_r4 != NULL) {
        M2C_FIELD(temp_r4, u8 *, 0xFE9) = 1U;
    }
}

