/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetLoadedTitle ov005_02202524_usa_m2c_stackargs_sweep_sp2p4_natural
#define MarkControl ov005_022026c4_usa_m2c_stackargs_sweep_sp2p4_natural
#define GetReceiveBody ov005_02202954_usa_m2c_stackargs_sweep_sp2p4_natural
#define GetSendBody ov005_022029dc_usa_m2c_stackargs_sweep_sp2p4_natural
#define gSaveWorkBuffer target_021a5d24
#define gSaveWorkBufferTitle target_021a5d40
#define GetReceiveBuffer target_02202904
#define GetSendBuffer target_0220298c
#define MoveSelectionMark target_022026f8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 gSaveWorkBuffer;
extern s32 gSaveWorkBufferTitle;
void * GetReceiveBuffer(void *, void **, s32 *);
void * GetSendBuffer(void *, void **, s32 *);
void MoveSelectionMark(void *, void *, s32);

s32 * GetLoadedTitle(void *arg0, s32 arg1) {
    s32 *var_r0;

    var_r0 = NULL;
    switch (arg1) {
    case 2:
        M2C_FIELD(&gSaveWorkBuffer, s8 *, 0x34) = 0;
        var_r0 = &gSaveWorkBufferTitle;
        
    default:
        return var_r0;
    case 0:
        M2C_FIELD(&gSaveWorkBuffer, s8 *, 0x34) = 0;
        return &gSaveWorkBufferTitle;
    case 1:
        M2C_FIELD(&gSaveWorkBuffer, s8 *, 0x34) = 0;
        return &gSaveWorkBufferTitle;
    }
}

void MarkControl(void *arg0, void *arg1) {
    s32 var_r4;

    if (arg1 == NULL) {
        return;
    }
    var_r4 = 0;
    do {
        MoveSelectionMark(arg0, arg1, var_r4);
        var_r4 += 1;
    } while (var_r4 < 4);
}

s32 GetReceiveBody(void *arg0, void **arg1, s32 *arg2) {
    s32 sp0;
    s32 temp_r0;

    sp0 = 0;
    temp_r0 = GetReceiveBuffer(arg0, arg1, &sp0) + 0x100;
    if (arg2 != NULL) {
        *arg2 = sp0 - 0x100;
    }
    return temp_r0;
}

s32 GetSendBody(void *arg0, void **arg1, s32 *arg2) {
    s32 sp0;
    s32 temp_r0;

    sp0 = 0;
    temp_r0 = GetSendBuffer(arg0, arg1, &sp0) + 0x100;
    if (arg2 != NULL) {
        *arg2 = sp0 - 0x100;
    }
    return temp_r0;
}

