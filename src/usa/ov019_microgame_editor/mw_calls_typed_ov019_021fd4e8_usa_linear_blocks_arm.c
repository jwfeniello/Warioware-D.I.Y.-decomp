/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEditingRule ov019_021fd4e8_usa_linear_blocks
#define MemCopyAsm target_020956d8
#define gSaveWriteRecord target_021cb850
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* CurrentGame, the game being edited. Its address goes through an
 * integer cast: read directly, the address is loaded twice. */
extern u8 gSaveWriteRecord[];
#define CURRENT_GAME (*(u8 **)(u32)gSaveWriteRecord)
/* (source, destination, size). */
extern void MemCopyAsm(const void *, void *, u32);

/* Copies the selected rule (`rule` of `object`) from the game into
 * editingRule, and win-condition group `rule` into editingWinGroup. */
void LoadEditingRule(MicrogameEditor *editor) {
    MemCopyAsm(editor->rule * GAME_RULE_SIZE + (editor->object * GAME_RULES_PER_OBJECT + (CURRENT_GAME + GAME_RULES)),
               &editor->editingRule, GAME_RULE_SIZE);
    MemCopyAsm(editor->rule * 6 + (CURRENT_GAME + GAME_WIN_CONDITIONS), &editor->editingWinGroup, 6);
}
