/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsEditorRuleConditionSet ov019_02206654_usa_m2c
#define IsRuleValueTwo target_0202e58c
#define gSaveManagerHigh target_021cad24
#define gEditLock target_021a2c24
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_editor.h"

extern M2C_UNK gSaveManagerHigh;
extern s32 gEditLock;   /* EDIT_SESSION_LESSON while a lesson runs */
s32 IsRuleValueTwo();

/* The game being edited: the pointer at data_021cad24 + 0xB2C (CurrentGame).
 * The relocation names data_021cad24, so it is addressed from there. */
#define EDITED_GAME (*(u8 **)((u8 *)&gSaveManagerHigh + 0xB2C))

/* Returns 1 in a lesson when IsRuleValueTwo holds for the rules of the
 * edited game. */
s32 IsEditorRuleConditionSet(void) {
    if ((gEditLock == EDIT_SESSION_LESSON) && (IsRuleValueTwo(EDITED_GAME + GAME_RULES) != 0)) {
        return 1;
    }
    return 0;
}
