/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMicrogameArchiveEntry_021e0270 ov019_021e0270_usa_context
#define CopyObjectRuleActionToSave ov019_021e02bc_usa_context
#define CopyMicrogameRuleEntries target_02030054
#define CopyObjectRuleAction target_0203013c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

 CopyMicrogameRuleEntries();
 CopyObjectRuleAction();
extern M2C_UNK target_021b5d24;
extern s32 target_021c5d24;

void LoadMicrogameArchiveEntry_021e0270(s32 arg0, s32 arg1, s32 arg2) {
    CopyMicrogameRuleEntries((s32) &target_021b5d24, (void *) target_021c5d24, arg1, arg1, arg2);
}

void CopyObjectRuleActionToSave(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    CopyObjectRuleAction((s32) &target_021b5d24, (void *) target_021c5d24, arg1, arg1, arg2, arg3);
}

