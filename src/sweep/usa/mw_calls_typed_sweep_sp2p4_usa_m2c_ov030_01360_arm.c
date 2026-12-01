/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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
 target_0223fc94();
extern u16 *target_022557c0;

void ov030_0223effc_usa_m2c_sweep_sp2p4_byte(u16 *arg0) {
    target_022557c0 = arg0;
    target_0223fc94(((void *)arg0) + 0x1B160);
    M2C_FIELD(target_022557c0, s32 *, 0x1B140) = 0;
    M2C_FIELD(target_022557c0, s32 *, 0x1B144) = 0;
}

