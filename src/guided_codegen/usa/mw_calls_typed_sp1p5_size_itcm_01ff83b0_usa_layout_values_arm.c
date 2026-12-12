/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillCanvasRowWithColor itcm_01ff83b0_usa_layout_values
#define FlushAndStartDmaCopy target_02002ac0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_020c88a4;
extern s32 FlushAndStartDmaCopy();

void FillCanvasRowWithColor(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s8 outgoing_0;

    if (M2C_FIELD(arg0, u16 *, 0x14) == 0) {
        outgoing_0 = 1;
        FlushAndStartDmaCopy((s32) &target_020c88a4, M2C_FIELD(arg0, s32 *, 4) + arg1, arg2 | ((arg2 << 0x1C) | (arg2 << 0x18) | (arg2 << 0x14) | (arg2 << 0x10) | (arg2 << 0xC) | (arg2 << 8) | (arg2 * 0x10)), arg3, outgoing_0);
        return;
    }
    outgoing_0 = 1;
    FlushAndStartDmaCopy((s32) &target_020c88a4, M2C_FIELD(arg0, s32 *, 4) + arg1, arg2 | ((arg2 << 0x18) | (arg2 << 0x10) | (arg2 << 8)), arg3, outgoing_0);
}
