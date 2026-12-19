/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ghttpStartup target_02059fc8
#define DWCi_ProcessMatchSynPacket target_0221bfb4
#define DWCs_ClearSendPool target_02221b5c
#define DWCi_RemoveAllDWCGHTTPParamEntry target_02222db4
/* NAMES END */

typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ghttpStartup();
 target_0205a01c();
 DWCi_ProcessMatchSynPacket();
 DWCs_ClearSendPool();
 DWCi_RemoveAllDWCGHTTPParamEntry();
extern s32 target_022222f8();
extern s32 target_0225319c;
extern void *target_022531a0;

s32 ov030_02222774_usa_m2c(void) {
    s32 temp_r1;

    if ((s32) M2C_FIELD(&target_022531a0, s32 *, 4) <= 0) {
        return 1;
    }
    target_0205a01c();
    temp_r1 = M2C_FIELD(&target_022531a0, s32 *, 4) - 1;
    M2C_FIELD(&target_022531a0, s32 *, 4) = temp_r1;
    if (temp_r1 == 0) {
        DWCi_RemoveAllDWCGHTTPParamEntry();
    }
    return 1;
}

void ov030_022222dc_usa_m2c(void) {
    target_0225319c = 0;
    DWCs_ClearSendPool();
}

void ov030_02222250_usa_m2c(s32 arg0) {
    s32 temp_r1;

    if (target_0225319c == 0) {
        return;
    }
    temp_r1 = arg0 * 0x30;
    M2C_FIELD((target_0225319c + temp_r1), s32 *, 0xC) = 0;
    M2C_FIELD((target_0225319c + temp_r1), s32 *, 0x10) = 0;
    M2C_FIELD((target_0225319c + temp_r1), s32 *, 0x14) = 0;
    M2C_FIELD((target_0225319c + temp_r1), s32 *, 0x18) = 0;
    M2C_FIELD((target_0225319c + temp_r1), s8 *, 0x1C) = 0;
    M2C_FIELD((target_0225319c + temp_r1), s32 *, 4) = 0;
    M2C_FIELD((target_0225319c + temp_r1), s32 *, 8) = 0;
    M2C_FIELD((target_0225319c + temp_r1), s8 *, 0x1D) = 0;
    M2C_FIELD((target_0225319c + temp_r1), s16 *, 0x22) = 0;
}

s32 ov030_02222750_usa_m2c(void) {
    ghttpStartup();
    M2C_FIELD(&target_022531a0, s32 *, 4) = (s32) (M2C_FIELD(&target_022531a0, s32 *, 4) + 1);
    return 1;
}

void ov030_022226f0_usa_m2c(s32 arg0, M2C_UNK arg1) {
    u16 temp_r1;
    void *temp_r0;

    temp_r0 = (void *) target_022222f8();
    M2C_FIELD(temp_r0, u8 *, 0x1D) = (u8) M2C_FIELD(temp_r0, u8 *, 0x1E);
    temp_r1 = M2C_FIELD(temp_r0, u16 *, 0x22);
    if ((temp_r1 != 2) && (temp_r1 != 3) && (temp_r1 != 4)) {
        return;
    }
    DWCi_ProcessMatchSynPacket(arg0, temp_r1, arg1);
}

