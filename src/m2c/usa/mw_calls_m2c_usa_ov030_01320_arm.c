/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessSoundUpdateLocked target_0208bf3c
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


 ProcessSoundUpdateLocked();
 target_02244b80();
 target_02244c28();
extern s32 target_022557b0;
void target_0223d8f0();

void ov030_0223d268_usa_m2c(void) {
    ProcessSoundUpdateLocked();
}

s32 ov030_0223d0c8_usa_m2c(u32 arg0) {
    if (arg0 <= 0x39U) {
        return arg0 - 0x30;
    }
    if (arg0 <= 0x46U) {
        return arg0 - 0x37;
    }
    return arg0 - 0x57;
}

void ov030_0223d7c8_usa_m2c(void) {
    M2C_FIELD(M2C_FIELD(&target_022557b0, void **, 4), s8 *, 0x18) = 1;
    M2C_FIELD(M2C_FIELD(&target_022557b0, void **, 4), s32 *, 0x14) = target_02244b80(0, target_0223d8f0, 0, 0x78);
}

s32 ov030_0223d8d0_usa_m2c(void) {
    if (M2C_FIELD(M2C_FIELD(&target_022557b0, void **, 4), s32 *, 0x14) != 0) {
        return 1;
    }
    return 0;
}

void ov030_0223d7a0_usa_m2c(s32 arg0) {
    target_02244c28(0, arg0);
    M2C_FIELD(M2C_FIELD(&target_022557b0, void **, 4), s32 *, 0x14) = 0;
}

