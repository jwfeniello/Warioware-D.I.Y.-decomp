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


 target_021df270();
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020c975c;
extern s32 target_0200eeec();

void ov028_021df478_usa_context(s32 arg0, s32 arg1) {
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F0) = (s32) (0 - target_0200eeec((void *) arg1));
    M2C_FIELD(&target_020c94f4, s32 *, 0xC8) = (s32) (0 - (target_0200eeec((void *) arg1) - 0xC0));
}

void ov028_021df240_usa_context(void *arg0, s32 arg1) {
    if (((u32) (M2C_FIELD(arg1, u8 *, 0x20) << 0x1C) >> 0x1F) == 0) {
        return;
    }
    if (!(M2C_FIELD(&target_020c975c, s32 *, 4) & 1)) {
        return;
    }
    target_021df270(arg0, (void *) arg1);
}

