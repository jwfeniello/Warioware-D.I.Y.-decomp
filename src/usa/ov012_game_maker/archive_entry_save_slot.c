typedef int s32;

s32 ImportObjectAnimations();
s32 CopyMicrogameRuleEntries();
extern s32 gWorkCreation;  /* gSaveManager.workBuffers[1] (wwdiy/save.h) */
extern void *target_021c5d24;    /* gSaveManager + 0x23000 */

/* Copies the rule entries of object `object` (to the same object, with
 * `mode`) between workBuffers[1] and data_021c5d24 (CopyMicrogameRuleEntries). */
void LoadMicrogameArchiveEntry_021ea0c0(s32 scene, s32 object, s32 mode) {
    CopyMicrogameRuleEntries(&gWorkCreation, target_021c5d24, object, object, mode);
}

/* The same for entry `slot` with 0202f1a8 (ImportMakerObject uses
 * it to copy an object's art; probably the object copy). */
void LoadSaveRecordSlot(s32 scene, s32 slot) {
    ImportObjectAnimations(&gWorkCreation, target_021c5d24, slot, slot, 0);
}
