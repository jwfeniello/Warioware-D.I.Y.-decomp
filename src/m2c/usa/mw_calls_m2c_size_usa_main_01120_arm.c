/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckNetworkRequestReady main_02025d0c_usa_m2c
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

s32 CheckNetworkRequestReady(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0xFF0) != 0) {
        MemClearWrapper(0x1D33);
    }
    if (M2C_FIELD(arg0, u8 *, 0xFEC) == 0) {
        M2C_FIELD(arg0, s32 *, 0xFF0) = 0;
        M2C_FIELD(arg0, u8 *, 0xFF4) = 1U;
        return 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0xFF0) != 0) {
        M2C_FIELD(arg0, s32 *, 0xFF0) = 0;
        M2C_FIELD(arg0, u8 *, 0xFF4) = 1U;
        return 0;
    }
    if (M2C_FIELD(arg0, u8 *, 0xFF4) != 0) {
        M2C_FIELD(arg0, s32 *, 0xFF0) = 0;
        M2C_FIELD(arg0, u8 *, 0xFF4) = 1U;
        return 0;
    }
    return 1;
}

