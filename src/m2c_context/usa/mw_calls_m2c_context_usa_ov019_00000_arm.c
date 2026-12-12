/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMicrogameArchiveEntry_021e0270 ov019_021e0270_usa_context
#define CopyObjectRuleActionToSave ov019_021e02bc_usa_context
#define CopyMicrogameRuleEntries target_02030054
#define CopyObjectRuleAction target_0203013c
/* NAMES END */
typedef int s32;
typedef s32 M2C_UNK;

 CopyMicrogameRuleEntries();
 CopyObjectRuleAction();
/* data_021b5d24 is the game being edited; data_021c5d24 points at another
 * copy of the game data, probably the one the editor was opened with. */
extern M2C_UNK target_021b5d24;
extern s32 target_021c5d24;

/* Copies rule `rule` of `object` from the copy at data_021c5d24 back into
 * the edited game (CopyMicrogameRuleEntries(game, from, src, dst, rule)).
 * The source object is also passed as the destination. */
void LoadMicrogameArchiveEntry_021e0270(s32 editor, s32 object, s32 rule) {
    CopyMicrogameRuleEntries((s32) &target_021b5d24, (void *) target_021c5d24, object, object, rule);
}

/* Copies one action of a rule of `object` from the copy at data_021c5d24
 * back into the edited game (CopyObjectRuleAction(game, from, src, dst, rule,
 * action)). */
void CopyObjectRuleActionToSave(s32 editor, s32 object, s32 rule, s32 action) {
    CopyObjectRuleAction((s32) &target_021b5d24, (void *) target_021c5d24, object, object, rule, action);
}
