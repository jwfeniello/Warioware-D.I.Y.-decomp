/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetChannelPeerInfo main_0201dfa8_usa_m2c_sweep_sp2p4_byte
#define MemCopyWrapper target_0201856c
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
 MemCopyWrapper();

s32 GetChannelPeerInfo(void *arg0, u32 arg1) {
    s32 temp_r1;

    if (arg1 >= 4U) {
        MemCopyWrapper(0x16BA);
    }
    if (arg1 < (u32) M2C_FIELD(arg0, u8 *, 0x25)) {
        temp_r1 = (arg1 * 0xC4) + (s32) (((void *)arg0) + 0x1C94);
        if ((u32) M2C_FIELD(temp_r1, u16 *, 0xC0) > 0x3CU) {
            return temp_r1 + 0x54;
        }
    }
    return 0;
}

