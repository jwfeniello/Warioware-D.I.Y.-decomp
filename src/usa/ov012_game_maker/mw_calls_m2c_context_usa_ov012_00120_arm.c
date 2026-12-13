/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMicrogameArchiveEntry_021ea0c0 ov012_021ea0c0_usa_context
#define LoadSaveRecordSlot ov012_021ea050_usa_context
#define CopyMicrogameRuleEntries target_02030054
#define ImportObjectAnimations target_0202f1a8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

 ImportObjectAnimations();
 CopyMicrogameRuleEntries();
extern M2C_UNK target_021b5d24;  /* gSaveManager.workBuffers[1] (wwdiy/save.h) */
extern void *target_021c5d24;    /* gSaveManager + 0x23000 */

/* Copies the rule entries of object `object` (to the same object, with
 * `mode`) between workBuffers[1] and data_021c5d24 (CopyMicrogameRuleEntries). */
void LoadMicrogameArchiveEntry_021ea0c0(s32 scene, s32 object, s32 mode) {
    CopyMicrogameRuleEntries((s32) &target_021b5d24, target_021c5d24, object, object, mode);
}

/* The same for entry `slot` with 0202f1a8 (OpenCreationRecordPreview uses
 * it to copy an object's art; probably the object copy). */
void LoadSaveRecordSlot(s32 scene, s32 slot) {
    ImportObjectAnimations(&target_021b5d24, target_021c5d24, slot, slot, 0);
}
