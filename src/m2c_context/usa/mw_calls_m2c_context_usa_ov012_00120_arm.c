/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMicrogameArchiveEntry_021ea0c0 ov012_021ea0c0_usa_context
#define LoadSaveRecordSlot ov012_021ea050_usa_context
#define CopyMicrogameRuleEntries target_02030054
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

 target_0202f1a8();
 CopyMicrogameRuleEntries();
extern M2C_UNK target_021b5d24;
extern void *target_021c5d24;

void LoadMicrogameArchiveEntry_021ea0c0(s32 arg0, s32 arg1, s32 arg2) {
    CopyMicrogameRuleEntries((s32) &target_021b5d24, target_021c5d24, arg1, arg1, arg2);
}

void LoadSaveRecordSlot(s32 arg0, s32 arg1) {
    target_0202f1a8(&target_021b5d24, target_021c5d24, arg1, arg1, 0);
}

