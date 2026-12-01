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


 target_0208caf4();
 target_0208cb70();
 target_0208cc9c();
 target_0208cd48();
 target_0208eed4();
 target_0208f074();
 target_02093be4();
 target_02093c68();
 target_0209628c();
extern M2C_UNK target_021d3930;
extern M2C_UNK target_021d3fa8;
extern u32 target_020c7bd0;
void target_0208f170();

void main_0208ef38_usa_m2c(void *arg0) {
    s32 temp_r1;
    s32 temp_r1_2;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0x120);
    if (temp_r1 == 0) {
        return;
    }
    temp_r1_2 = temp_r1 - 1;
    M2C_FIELD(arg0, s32 *, 0x120) = temp_r1_2;
    if (temp_r1_2 != 0) {
        return;
    }
    target_0208caf4();
}

void main_0208eff8_usa_m2c(M2C_UNK arg0, M2C_UNK arg1, u32 arg2) {
    target_0208f074(arg2);
    target_0208cc9c(arg0, arg1, 0, 0x7D00, 2, target_0208f170, &target_020c7bd0);
}

void main_0208ee3c_usa_m2c(M2C_UNK *arg0) {
    target_02093be4(&target_021d3fa8);
    if (M2C_FIELD(&target_021d3930, s32 *, 4) != 0) {
        target_02093be4(M2C_FIELD(&target_021d3930, s32 *, 4) + 0x4C8);
    }
    if (((s32) (M2C_FIELD(arg0, s32 *, 0x110) << 0x1E) >> 0x1F) != 0) {
        target_0208cb70(arg0);
    }
    if (((s32) (M2C_FIELD(arg0, s32 *, 0x110) << 0x1F) >> 0x1F) != 0) {
        M2C_FIELD(arg0, M2C_UNK (**)(M2C_UNK *), 0x170)(arg0);
    }
    target_0208eed4(arg0);
    target_02093c68(&target_021d3fa8);
    if (M2C_FIELD(&target_021d3930, s32 *, 4) == 0) {
        return;
    }
    target_02093c68(M2C_FIELD(&target_021d3930, s32 *, 4) + 0x4C8);
}

void main_0208f04c_usa_m2c(void) {
    if (target_020c7bd0 == 1) {
        target_0209628c(0);
    }
    target_0208cd48();
}

void main_0208f650_usa_m2c(void *arg0) {
    s32 temp_r2;

    temp_r2 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_r2 < (s32) M2C_FIELD(arg0, s32 *, 0xC)) {
        M2C_FIELD(arg0, s32 *, 8) = (s32) (temp_r2 + 1);
    }
}

s32 main_0208f668_usa_m2c(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 8) >= (s32) M2C_FIELD(arg0, s32 *, 0xC)) {
        return 1;
    }
    return 0;
}

