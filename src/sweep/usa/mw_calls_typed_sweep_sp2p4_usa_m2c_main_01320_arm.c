/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadAndVerifyGraphicsBuffer main_0202b510_usa_m2c_sweep_sp2p4_byte
#define ReadDeviceDataWithRetry target_02006d1c
#define MemFill32 target_02095568
#define ByteChecksum target_0202d3e8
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
 ReadDeviceDataWithRetry();
 MemFill32();
extern M2C_UNK target_0219f920;
s32 ByteChecksum();

void LoadAndVerifyGraphicsBuffer(s32 arg0, s32 arg1, s32 *arg2, s32 arg3) {
    s8 temp_ip;

    temp_ip = M2C_FIELD((arg0 + arg1), s8 *, 0x18);
    if ((u32) (u8) temp_ip > 1U) {
        return;
    }
    ReadDeviceDataWithRetry(&target_0219f920, ((temp_ip + (arg1 * 2)) << 0x10) + 0x20000, arg2, arg3 + 4);
    if (*arg2 == ByteChecksum(((void *)arg2) + 4, arg3)) {
        return;
    }
    MemFill32(0, ((void *)arg2) + 4, arg3);
}

