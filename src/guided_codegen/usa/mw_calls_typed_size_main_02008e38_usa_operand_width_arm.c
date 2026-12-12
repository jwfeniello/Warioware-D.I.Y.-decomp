/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillBackgroundLayerDma main_02008e38_usa_operand_width
#define gDmaQueue target_020c88a4
#define FlushAndStartDmaFill target_02002b4c_a3951875510
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 gDmaQueue;

void FillBackgroundLayerDma(void *arg0, s32 arg1, s32 arg2, u16 arg3) {
    extern void FlushAndStartDmaFill(M2C_UNK *, s32, u16, s32, s32);
    extern void target_02002b4c_a1982784188(M2C_UNK *, s32, u16, s32, s32);
    s32 outgoing_0;
    s32 temp_lr;
    s32 var_r0;

    temp_lr = M2C_FIELD(arg0, s32 *, 4);
    if (temp_lr == 0) {
        return;
    }
    if (arg3 & 1) {
        return;
    }
    if (M2C_FIELD(arg0, u16 *, 0xE) == 1) {
        var_r0 = 1;
    } else {
        var_r0 = 2;
    }
    switch (var_r0) {
    case 1:
        outgoing_0 = 1;
        target_02002b4c_a1982784188(&gDmaQueue, temp_lr + arg1, (u16) ((u8) arg2 | ((u8) arg2 << 8)), arg3, outgoing_0);
        return;
    case 2:
        outgoing_0 = 1;
        FlushAndStartDmaFill(&gDmaQueue, temp_lr + arg1, arg2, arg3, outgoing_0);
        return;
    }
}
