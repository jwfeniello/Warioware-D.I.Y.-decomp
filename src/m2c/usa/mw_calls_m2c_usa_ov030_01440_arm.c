/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSoundChannelLocked target_020a0b2c
#define StartOwnerBroadcast target_0223f03c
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


 target_020989ec();
 ConfigureSoundChannelLocked();
 StartOwnerBroadcast();
 target_02240930();
 target_02241000();
extern void *target_022557cc;

void ov030_0224157c_usa_m2c(void) {
    StartOwnerBroadcast(M2C_FIELD(target_022557cc, s32 *, 0xAC8), M2C_FIELD(target_022557cc, u16 *, 0x648));
}

s32 ov030_02241080_usa_m2c(void) {
    u8 temp_r0;

    temp_r0 = M2C_FIELD(target_022557cc, u8 *, 0xA90);
    if ((temp_r0 != 1) && (temp_r0 != 0x1A) && (temp_r0 != 0x1D)) {
        return 0;
    }
    target_02241000();
    target_02240930();
    M2C_FIELD(target_022557cc, u8 *, 0xA90) = 2U;
    return 1;
}

void ov030_02241f6c_usa_m2c(M2C_UNK arg0) {
    target_020989ec(arg0, 0);
}

void ov030_022414c4_usa_m2c(void) {
    ConfigureSoundChannelLocked(1);
}

