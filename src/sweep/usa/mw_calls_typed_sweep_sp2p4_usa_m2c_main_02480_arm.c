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
 target_02060b9c();
 target_02060bcc();
extern u8 target_020c50c4;
extern u8 target_020c51fc;
extern u8 target_020c5344;
extern u8 target_020c535c;

s32 main_020648a0_usa_m2c_sweep_sp2p4_byte(M2C_UNK **arg0, s32 arg1, s32 arg2) {
    M2C_UNK *temp_r4;

    temp_r4 = *arg0;
    target_02060b9c(arg0, ((void *)temp_r4) + 0x210, &target_020c5344);
    target_02060bcc(arg0, ((void *)temp_r4) + 0x210, M2C_FIELD(temp_r4, s32 *, 0x198));
    target_02060b9c(arg0, ((void *)temp_r4) + 0x210, &target_020c50c4);
    target_02060bcc(arg0, ((void *)temp_r4) + 0x210, arg1);
    target_02060b9c(arg0, ((void *)temp_r4) + 0x210, &target_020c535c);
    target_02060bcc(arg0, ((void *)temp_r4) + 0x210, arg2);
    target_02060b9c(arg0, ((void *)temp_r4) + 0x210, &target_020c51fc);
    return 0;
}

