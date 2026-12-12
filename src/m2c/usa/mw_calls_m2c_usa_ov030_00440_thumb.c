
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_02222e35();
extern M2C_UNK target_022531a8;

void ov030_022239e8_usa_m2c(s32 arg0) {
    M2C_FIELD(&target_022531a8, s32 *, 0x10) = arg0;
}

void ov030_02223964_usa_m2c(void) {
    if (M2C_FIELD(&target_022531a8, s32 *, 0xC) != 0) {
        target_02222e35();
        M2C_FIELD(&target_022531a8, s32 *, 0xC) = 0;
    }
    if (M2C_FIELD(&target_022531a8, s32 *, 4) != 0) {
        target_02222e35();
        M2C_FIELD(&target_022531a8, s32 *, 4) = 0;
    }
}

s32 ov030_022239f4_usa_m2c(void) {
    return M2C_FIELD(&target_022531a8, s32 *, 0x10);
}

