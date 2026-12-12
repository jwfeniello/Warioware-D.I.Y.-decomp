/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyCurrentEditorCellData ov019_021fd558_usa_m2c_consensus_sweep_dsi12_natural_o2p
#define CountUsedEditorObjectSlots target_0202eca8
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern void *target_021cb850;   /* CurrentGame: the game being edited */
s32 CountUsedEditorObjectSlots(void *, s32, s32, SavedRule *);
void MemCopyAsm(void *, u32, u32);   /* (source, destination, size) */

/* Stores the copies the editor works on back into the edited game:
 * editingRule becomes rule `rule` of the selected object
 * (CountUsedEditorObjectSlots copies its last argument into the game) and
 * editingWinGroup becomes win-condition group `rule`. */
void CopyCurrentEditorCellData(MicrogameEditor *editor) {
    CountUsedEditorObjectSlots(target_021cb850, editor->object, editor->rule, &editor->editingRule);
    MemCopyAsm(&editor->editingWinGroup, (editor->rule * sizeof(SavedWinConditionGroup)) + (s32) ((u8 *) target_021cb850 + GAME_WIN_CONDITIONS), sizeof(SavedWinConditionGroup));
}
