/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsValidArchiveHeader main_0202da58_usa_m2c_sweep_sp2p4_byte
#define strncmp target_020ab684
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
extern M2C_UNK target_020b7d00;
s32 strncmp();

s32 IsValidArchiveHeader(void *arg0) {
    if (strncmp(((void *)arg0) + 8, &target_020b7d00, 8) != 0) {
        return 0;
    }
    if ((u32) M2C_FIELD(arg0, u16 *, 0) <= 0x10U) {
        return 0;
    }
    if ((u32) M2C_FIELD(arg0, u16 *, 2) > 0x10U) {
        return 1;
    }
    return 0;
}

