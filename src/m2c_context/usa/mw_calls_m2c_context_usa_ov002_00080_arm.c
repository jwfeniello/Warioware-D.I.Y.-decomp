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


 target_0200136c();
 target_02009380();
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021f2568;
extern M2C_UNK target_021f257c;
extern s32 target_0200eed4();
extern s32 target_0200eeec();
extern s32 target_021f2414;

void ov002_021e5810_usa_context(void *arg0, s32 arg1) {
    u8 temp_r0;

    target_0200136c(&target_021f2414);
    temp_r0 = M2C_FIELD(arg1, u8 *, 0xBC);
    switch (temp_r0) {
    case 0:
        target_02009380(&target_021a0af8, (s32) &target_021f2568, 0, 0);
        break;
    case 1:
        target_02009380(&target_021a0af8, (s32) &target_021f257c, 0, 0);
        break;
    }
    M2C_FIELD(arg1, u8 *, 0xBC) = (u8) (M2C_FIELD(arg1, u8 *, 0xBC) + 1);
}

void ov002_021e5984_usa_context(void *arg0, s32 arg1) {
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x10) | 8);
    M2C_FIELD(&target_020c94f4, s32 *, 0xCC) = (s32) (0 - target_0200eed4((void *) arg1));
    M2C_FIELD(&target_020c94f4, s32 *, 0xD0) = (s32) (0 - target_0200eeec((void *) arg1));
}

void ov002_021e5358_usa_context(void *arg0, s32 arg1) {
    M2C_FIELD(&target_020c94f4, s32 *, 0x138) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x138) | 2);
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E4) = (s32) (0 - target_0200eed4((void *) arg1));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E8) = 0;
}

void ov002_021e53e0_usa_context(void *arg0, s32 arg1) {
    s32 temp_r2;

    M2C_FIELD(&target_020c94f4, s32 *, 0x138) = (s32) (M2C_FIELD(&target_020c94f4, s32 *, 0x138) | 0xA);
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E4) = (s32) (0 - target_0200eed4((void *) arg1));
    temp_r2 = 0 - target_0200eeec((void *) arg1);
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E8) = temp_r2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F4) = (s32) M2C_FIELD(&target_020c94f4, s32 *, 0x1E4);
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F8) = temp_r2;
}

