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


 target_0205065c();
 target_020574bc();
 target_02057f68();
extern s32 target_0205bcec();

void main_0205be6c_usa_context(void *arg0) {
    s32 temp_r1;

    target_020574bc(arg0, 0, 0);
    target_0205065c();
    if (target_0205bcec(arg0) == 0) {
        M2C_FIELD(arg0, s32 *, 0x120) = 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = 3;
        return;
    }
    temp_r1 = M2C_FIELD(arg0, s32 *, 0x28);
    if ((temp_r1 == 1) && (M2C_FIELD(arg0, s32 *, 0x194) == 0)) {
        target_02057f68(M2C_FIELD(arg0, s32 *, 4), 1);
    } else if ((temp_r1 != 1) && (M2C_FIELD(arg0, s32 *, 0x194) != 0)) {
        target_02057f68(M2C_FIELD(arg0, s32 *, 4), 0);
    }
    M2C_FIELD(arg0, s32 *, 0x10) = 1;
    target_020574bc(arg0, 0, 0);
}

