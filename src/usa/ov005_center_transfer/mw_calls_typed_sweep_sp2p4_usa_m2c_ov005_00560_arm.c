/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTransferEntryStatusText ov005_021f84b0_usa_m2c_sweep_sp2p4_natural
#define SyncTransferSlotFlag ov005_021f85fc_usa_m2c_sweep_sp2p4_byte
#define SetTransferDialogText target_021fc71c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetTransferDialogText();
extern M2C_UNK gMessageBank;
extern s32 target_021a2b84;
extern s32 target_021a2bc8;
extern void *target_021a2b90;
s32 GetMessageString();

void DrawTransferEntryStatusText(void *arg0) {
    s32 var_r1;

    if ((s32) target_021a2b84 < 0) {
        return;
    }
    if (M2C_FIELD((target_021a2b90 + (target_021a2b84 + (target_021a2bc8 * 5))), u8 *, 0x69A) != 0) {
        var_r1 = 0x70012;
    } else {
        var_r1 = 0x70015;
    }
    SetTransferDialogText(arg0, GetMessageString(&gMessageBank, var_r1), 0);
}

void SyncTransferSlotFlag(void *arg0) {
    void *temp_r3;

    temp_r3 = ((void *)arg0) + 0x4ADC;
    M2C_FIELD(temp_r3, u8 *, 0x30C) = (u8) ((M2C_FIELD(temp_r3, u8 *, 0x30C) & ~1) | (((u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x22BD8), u8 *, 0xAC5C) << 0x1F) >> 0x1F) & 1));
}

