/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 OS_LockMutex();
 OS_UnlockMutex();
extern M2C_UNK target_02252744;

void ov030_02210b58_usa_m2c_sweep_sp2p4_natural(s32 arg0) {
    OS_LockMutex(M2C_FIELD(&target_02252744, void **, 8) + 0x13D8);
    M2C_FIELD(M2C_FIELD(&target_02252744, void **, 8), s32 *, 0x1004) = arg0;
    OS_UnlockMutex(M2C_FIELD(&target_02252744, void **, 8) + 0x13D8);
}

