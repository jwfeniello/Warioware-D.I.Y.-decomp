/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FlushAndStartDmaTransfer main_02017888_usa_local
#define DC_FlushRange target_02093e28
#define MemFill32 target_02095568
#define WaitCardCommand target_0209b210
#define ReturnZero_02093934 target_02093934
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK DC_FlushRange();
M2C_UNK MemFill32();
M2C_UNK WaitCardCommand();
s32 ReturnZero_02093934();

u32 FlushAndStartDmaTransfer(void *arg0) {
    u32 temp_r0_2;
    u32 temp_r0;

    MemFill32(0, M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8));
    DC_FlushRange(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8));
    temp_r0_2 = (u32) (M2C_FIELD(arg0, u8 *, 0x2C) << 0x1F) >> 0x1F;
    if (temp_r0_2 != 0) {
        return temp_r0_2;
    }
    if (ReturnZero_02093934() == 0) {
        WaitCardCommand(arg0 + 0x10);
    }
    temp_r0 = (M2C_FIELD(arg0, u8 *, 0x2C) & ~1) | 1;
    M2C_FIELD(arg0, u8 *, 0x2C) = temp_r0;
    return (u32) temp_r0;
}

