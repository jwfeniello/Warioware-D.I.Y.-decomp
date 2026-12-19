/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define aoss_aoss_set_error ov030_022239e8_usa_m2c
#define aoss_aoss_release ov030_02223964_usa_m2c
#define aoss_aoss_get_error ov030_022239f4_usa_m2c
/* NAMES END */

typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_02222e35();
extern M2C_UNK target_022531a8;

void aoss_aoss_set_error(s32 arg0) {
    M2C_FIELD(&target_022531a8, s32 *, 0x10) = arg0;
}

void aoss_aoss_release(void) {
    if (M2C_FIELD(&target_022531a8, s32 *, 0xC) != 0) {
        target_02222e35();
        M2C_FIELD(&target_022531a8, s32 *, 0xC) = 0;
    }
    if (M2C_FIELD(&target_022531a8, s32 *, 4) != 0) {
        target_02222e35();
        M2C_FIELD(&target_022531a8, s32 *, 4) = 0;
    }
}

s32 aoss_aoss_get_error(void) {
    return M2C_FIELD(&target_022531a8, s32 *, 0x10);
}

