/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferEntrySprites ov005_022026c4_usa_m2c_abi_sweep_sp2p4_natural
#define GetTransferRecordPayloadBuffer ov005_02202954_usa_m2c_abi_sweep_sp2p4_natural
#define GetTransferPromptPayloadBuffer ov005_022029dc_usa_m2c_abi_sweep_sp2p4_natural
#define GetTransferBuffer_02202904 target_02202904
#define GetTransferBuffer_0220298c target_0220298c
#define MoveTransferPromptCursor target_022026f8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
#define NULL 0

extern s32 GetTransferBuffer_02202904();
extern s32 GetTransferBuffer_0220298c();
void MoveTransferPromptCursor();

void UpdateTransferEntrySprites(void *arg0, void *arg1) {
    s32 var_r4;

    if (arg1 == NULL) {
        return;
    }
    var_r4 = 0;
    do {
        MoveTransferPromptCursor(arg0, arg1, var_r4);
        var_r4 += 1;
    } while (var_r4 < 4);
}

s32 GetTransferRecordPayloadBuffer(s32 arg0, void **arg1, s32 *arg2) {
    s32 sp0;
    s32 temp_r0;

    sp0 = 0;
    temp_r0 = GetTransferBuffer_02202904(arg0, arg1, &sp0) + 0x100;
    if (arg2 != NULL) {
        *arg2 = sp0 - 0x100;
    }
    return temp_r0;
}

s32 GetTransferPromptPayloadBuffer(s32 arg0, void **arg1, s32 *arg2) {
    s32 sp0;
    s32 temp_r0;

    sp0 = 0;
    temp_r0 = GetTransferBuffer_0220298c(arg0, arg1, &sp0) + 0x100;
    if (arg2 != NULL) {
        *arg2 = sp0 - 0x100;
    }
    return temp_r0;
}

