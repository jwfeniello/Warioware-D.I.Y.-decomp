/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghiDoSecuringSession main_0205c2c4_usa_m2c_stackargs_sweep_sp2p4_frame_408
#define ghiAppendDataToBuffer target_02056f1c
#define ghiDecryptReceivedData target_0205756c
#define ghiDoReceive target_020576ac
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

s32 ghiAppendDataToBuffer(void *, M2C_UNK *, s32);
s32 target_02057324(void *);
s32 ghiDecryptReceivedData(void *);
s32 ghiDoReceive(void *, u8 *, s32 *);
void target_02057304(void *);
void target_020574bc(void *, u8 *, u8 *);

void ghiDoSecuringSession(void *arg0) {
    struct {
        s32 sp0;
        u8 sp4;
        u8 pad_5[1027];
    } frame;

    s32 temp_r0;

    if ((M2C_FIELD(arg0, s32 *, 0x198) == 0) && (M2C_FIELD(arg0, s32 (**)(void *, void *), 0x1A0)(arg0, arg0 + 0x190) == 3)) {
        M2C_FIELD(arg0, s32 *, 0x120) = 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = 0x11;
        return;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x64) < (s32) M2C_FIELD(arg0, s32 *, 0x60)) {
        if (target_02057324(arg0) == 0) {
            return;
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x64) < (s32) M2C_FIELD(arg0, s32 *, 0x60)) {
            return;
        }
        target_02057304(arg0 + 0x54);
        goto block_9;
    }
block_9:
    frame.sp0 = 0x401;
    temp_r0 = ghiDoReceive(arg0, &frame.sp4, &frame.sp0);
    if ((u32) (temp_r0 - 2) <= 1U) {
        M2C_FIELD(arg0, s32 *, 0x120) = 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = 0x11;
        return;
    }
    if (temp_r0 != 0) {
        return;
    }
    if (ghiAppendDataToBuffer(arg0 + 0xC0, (s32 *) &frame.sp4, frame.sp0) == 0) {
        return;
    }
    if (ghiDecryptReceivedData(arg0) == 0) {
        M2C_FIELD(arg0, s32 *, 0x120) = 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = 0x11;
        return;
    }
    if (M2C_FIELD(arg0, s32 *, 0x19C) == 0) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x10) = 5;
    target_020574bc(arg0, NULL, NULL);
}

