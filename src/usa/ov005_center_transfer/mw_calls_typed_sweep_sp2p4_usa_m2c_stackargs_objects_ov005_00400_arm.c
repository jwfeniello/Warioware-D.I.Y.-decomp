/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferPanelModeZero ov005_021f1474_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define OpenTransferPanelModeOne ov005_021f14b0_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define UpdateTransferButton12Enabled target_021f1550
#define SetTransferDialogTextForRecords target_021f15f4
#define RefreshTransferPanelEntrySprites target_02201b00
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02205238;
void UpdateTransferButton12Enabled();
void SetTransferDialogTextForRecords();
void RefreshTransferPanelEntrySprites();

void OpenTransferPanelModeZero(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x25F0) = 0;
    RefreshTransferPanelEntrySprites(arg0, (void *) arg1, M2C_FIELD(&target_02205238, const Copy2 *, 0x0));
    SetTransferDialogTextForRecords(arg0);
    UpdateTransferButton12Enabled(arg0, 0);
}

void OpenTransferPanelModeOne(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x25F0) = 1;
    RefreshTransferPanelEntrySprites(arg0, (void *) arg1, M2C_FIELD(&target_02205238, const Copy2 *, 0x0));
    SetTransferDialogTextForRecords(arg0);
    UpdateTransferButton12Enabled(arg0, 0);
}

