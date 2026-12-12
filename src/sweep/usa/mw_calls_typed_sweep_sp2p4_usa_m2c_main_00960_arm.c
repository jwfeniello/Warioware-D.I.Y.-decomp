/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitWideStringNameEntry main_02020b98_usa_m2c_sweep_sp2p4_byte
#define CopyWideStringName25 target_02020c24
#define MemClear target_020b68d0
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
 CopyWideStringName25();
 MemClear();
extern M2C_UNK target_020c0b4c;
extern M2C_UNK target_020c0b50;

void * InitWideStringNameEntry(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0x10;
    M2C_FIELD(arg0, s32 *, 0xC) = 1;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x20) = &target_020c0b4c;
    M2C_FIELD(arg0, M2C_UNK **, 0x24) = &target_020c0b4c;
    MemClear(((void *)arg0) + 0x28, 0x34);
    M2C_FIELD(arg0, s16 *, 0x5C) = 3;
    M2C_FIELD(arg0, s16 *, 0x5E) = 0x14;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    M2C_FIELD(arg0, s32 *, 0x68) = 0;
    M2C_FIELD(arg0, s8 *, 0x6C) = 0;
    CopyWideStringName25(arg0, &target_020c0b50);
    return arg0;
}

