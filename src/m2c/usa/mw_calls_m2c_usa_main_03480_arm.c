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


 target_0208c130();
 target_0208c460();
 target_0208c76c();
 target_0208c7b8();
 target_0208cd74();
 target_0208d2d0();
 target_020960e0();
 target_02096100();
 target_020961f4();
 target_020962f0();
 target_0209c3c0();
 target_0209c3d8();
extern M2C_UNK target_021d0540;
extern M2C_UNK target_021d0550;
extern M2C_UNK target_021d055c;
extern s32 target_021d2940;
void target_0208bfcc();
void target_0208c004();

void main_0208c110_usa_m2c(s32 arg0) {
    M2C_FIELD(&target_021d2940, s32 *, 4) = (s32) (M2C_FIELD(&target_021d2940, s32 *, 4) & ~(1 << arg0));
}

void main_0208c058_usa_m2c(s32 arg0) {
    if (arg0 == 0) {
        return;
    }
    target_02096100(arg0, 0);
    M2C_FIELD(&target_021d2940, s32 *, 8) = (s32) (M2C_FIELD(&target_021d2940, s32 *, 8) & ~arg0);
}

void main_0208c2dc_usa_m2c(s32 *arg0) {
    target_0208c7b8(*arg0);
}

void main_0208c0ac_usa_m2c(s32 arg0) {
    target_021d2940 &= ~arg0;
}

s32 main_0208c010_usa_m2c(s32 arg0) {
    if (arg0 == 0) {
        return 1;
    }
    if (arg0 & M2C_FIELD(&target_021d2940, s32 *, 8)) {
        return 0;
    }
    target_020960e0(arg0, 0);
    M2C_FIELD(&target_021d2940, s32 *, 8) = (s32) (M2C_FIELD(&target_021d2940, s32 *, 8) | arg0);
    return 1;
}

void main_0208bf6c_usa_m2c(void) {
    target_020961f4();
}

void main_0208c230_usa_m2c(M2C_UNK **arg0) {
    target_0208c76c(*arg0);
}

void main_0208beb4_usa_m2c(void) {
    if (M2C_FIELD(&target_021d0540, s32 *, 0xC) != 0) {
        return;
    }
    M2C_FIELD(&target_021d0540, s32 *, 0xC) = 1;
    target_020962f0();
    M2C_FIELD(&target_021d0540, void (**)(), 0x10) = target_0208bfcc;
    M2C_FIELD(&target_021d0540, s32 *, 0x14) = 0;
    M2C_FIELD(&target_021d0540, void (**)(), 0x1C) = target_0208c004;
    M2C_FIELD(&target_021d0540, s32 *, 0x20) = 0;
    target_0209c3c0(&target_021d0550);
    target_0209c3d8(&target_021d055c);
    target_0208c130();
    target_0208cd74();
    target_0208c460();
    M2C_FIELD(&target_021d0540, s8 *, 0) = -1;
    M2C_FIELD(&target_021d0540, s32 *, 4) = 1;
}

void main_0208c004_usa_m2c(void) {
    target_0208d2d0();
}

s32 main_0208c088_usa_m2c(s32 arg0) {
    if (arg0 & target_021d2940) {
        return 0;
    }
    target_021d2940 |= arg0;
    return 1;
}

