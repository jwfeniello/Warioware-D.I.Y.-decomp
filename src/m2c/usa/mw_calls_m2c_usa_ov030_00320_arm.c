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


 target_0206fb74();
 target_02215c0c();
 target_0221a00c();
 target_022208bc();
 target_02221b10();
extern M2C_UNK target_0225083c;
extern M2C_UNK target_02252a08;
extern M2C_UNK target_02252a1c;
s32 target_0205d86c();

void ov030_02219c7c_usa_m2c(void) {
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), M2C_UNK (**)(M2C_UNK, u8, s32), 0x2C)(0, M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), u8 *, 0x1D), M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x30));
    M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0) = 2;
}

s32 ov030_02219f1c_usa_m2c(s32 arg0) {
    s32 temp_r4;

    temp_r4 = target_0205d86c(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 4), arg0, &target_0225083c);
    target_0221a00c();
    return temp_r4;
}

s32 ov030_0221a7a8_usa_m2c(void) {
    return M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x20);
}

void ov030_0221a9cc_usa_m2c(void) {
    if (M2C_FIELD(&target_02252a1c, s32 *, 0x10) != 0) {
        M2C_FIELD(&target_02252a1c, s32 *, 0xC) = 1;
        return;
    }
    target_0206fb74();
}

void ov030_0221c724_usa_m2c(void) {
    target_02221b10(0);
    if (M2C_FIELD(&target_02252a1c, s32 *, 8) != 0) {
        target_02215c0c(4, M2C_FIELD(&target_02252a1c, s32 *, 8), 0);
        M2C_FIELD(&target_02252a1c, s32 *, 8) = 0;
    }
    target_022208bc();
    if (M2C_FIELD(&target_02252a1c, s32 *, 0) != 0) {
        target_02215c0c(4, M2C_FIELD(&target_02252a1c, s32 *, 0), 0);
        M2C_FIELD(&target_02252a1c, s32 *, 0) = 0;
    }
    M2C_FIELD(&target_02252a1c, s8 *, 0x1C) = 0;
    M2C_FIELD(&target_02252a1c, s8 *, 0x1D) = 0;
}

