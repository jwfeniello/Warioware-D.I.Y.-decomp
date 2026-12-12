/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PackCardTransferCommand main_0200289c_usa_compiled_candidate
#define EnqueueDmaRequest target_02002b8c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

void EnqueueDmaRequest(void *, void *);

void PackCardTransferCommand(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    struct {
        s32 sp0;
        s32 sp4;
        s32 sp8;
        s32 spC;
    } frame;

    s32 var_lr;
    s32 var_r1;

    frame.sp4 = (((frame.sp4 & 0xF0000000) | (arg1 & ~0xF0000000)) & ~0x30000000) | 0x30000000;
    if (arg4 != 0x10) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    frame.sp0 = arg2;
    if (var_r1 != 0) {
        var_lr = 1;
    } else {
        var_lr = 0;
    }
    frame.sp4 = (((frame.sp4 & ~0x40000000) | ((u32) (var_lr << 0x1F) >> 1)) & ~0x80000000) | 0x80000000;
    frame.sp8 = arg3;
    frame.spC = 0;
    EnqueueDmaRequest(arg0, &frame.sp0);
}
