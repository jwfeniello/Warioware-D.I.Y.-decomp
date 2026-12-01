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
 target_02001c0c();
 target_02001c20();
 target_0200a9fc();
 target_0200aa2c();
 target_0200aa6c();
 target_0200e4c8();

void main_0201147c_usa_m2c_sweep_sp2p4_byte(M2C_UNK *arg0, u32 *arg1) {
    target_02001c0c(((void *)arg0) + 8, ((void *)arg1) + 8);
    target_02001c20(arg0, arg1);
    target_02001c0c(((void *)arg0) + 4, ((void *)arg1) + 4);
}

void main_020118bc_usa_m2c_sweep_sp2p4_byte(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_FIELD(arg0, s32 *, 0xE0) = arg1;
    M2C_FIELD(arg0, s32 *, 0xE4) = arg2;
    if (arg2 != 0) {
        target_0200a9fc(((void *)arg0) + 0xC8);
        target_0200aa2c(((void *)arg0) + 0xC8, 0);
    }
    M2C_FIELD(arg0, u16 *, 0x164) = (u16) ((M2C_FIELD(arg0, u16 *, 0x164) & ~0x3FF) | (arg3 & (-0x400U >> 0x16)));
}

void main_02011920_usa_m2c_sweep_sp2p4_byte(void *arg0, void *arg1) {
    target_0200e4c8();
    M2C_FIELD(arg0, s16 *, 0x16C) = (s16) (M2C_FIELD(arg1, u8 *, 0) | 8);
    target_0200aa2c(((void *)arg0) + 0xC8, (s16) (M2C_FIELD(arg1, s16 *, 8) + M2C_FIELD(arg0, s16 *, 0x16E)));
}

void main_02011960_usa_m2c_sweep_sp2p4_byte(void *arg0, s32 arg1, s32 arg2) {
    target_0200aa2c(((void *)arg0) + 0xC8, (s16) (arg2 + (M2C_FIELD(arg0, s16 *, 0x16E) + M2C_FIELD((M2C_FIELD(arg0, s32 *, 4) + (arg1 * 2)), s16 *, 8))));
}

void main_02011994_usa_m2c_sweep_sp2p4_byte(void *arg0, s32 arg1, s32 arg2) {
    target_0200aa6c(((void *)arg0) + 0xC8, (s16) (arg2 + (M2C_FIELD(arg0, s16 *, 0x16E) + M2C_FIELD((M2C_FIELD(arg0, s32 *, 4) + (arg1 * 2)), s16 *, 8))));
}

