/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopActiveChannelIfFlagged main_020178dc_usa_local
#define MIC_StopAutoSampling target_0209b2a4
#define ReturnZero_02093934 target_02093934
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK MIC_StopAutoSampling();
s32 ReturnZero_02093934();

u32 StopActiveChannelIfFlagged(void *arg0) {
    u32 temp_r0_2;
    s32 temp_r0;

    temp_r0_2 = (u32) (M2C_FIELD(arg0, u8 *, 0x2C) << 0x1F) >> 0x1F;
    if (temp_r0_2 == 0) {
        return temp_r0_2;
    }
    if (ReturnZero_02093934() == 0) {
        MIC_StopAutoSampling();
    }
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x2C) & ~1;
    M2C_FIELD(arg0, u8 *, 0x2C) = temp_r0;
    return (u32) temp_r0;
}

