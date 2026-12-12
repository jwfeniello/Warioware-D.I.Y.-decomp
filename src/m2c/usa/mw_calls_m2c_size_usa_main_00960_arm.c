/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishBackgroundOperation main_02020c98_usa_m2c
#define FinishPendingOperation main_02020ce8_usa_m2c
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


 MemClearWrapper();

void FinishBackgroundOperation(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        MemClearWrapper(0x1A8);
    }
    if (M2C_FIELD(arg0, u8 *, 3) != 0) {
        MemClearWrapper(0x1A9);
    }
    if (M2C_FIELD(arg0, u8 *, 2) == 0) {
        M2C_FIELD(arg0, u8 *, 4) = 0U;
        M2C_FIELD(arg0, s8 *, 1) = 1;
    }
}

void FinishPendingOperation(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 2) == 0) {
        MemClearWrapper(0x1B6);
    }
    if (M2C_FIELD(arg0, u8 *, 1) != 0) {
        MemClearWrapper(0x1B7);
    }
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        M2C_FIELD(arg0, u8 *, 2) = 0U;
        M2C_FIELD(arg0, s8 *, 3) = 1;
    }
}

