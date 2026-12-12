/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshObjectSlotEditButtons ov019_021fab54_usa_recovered_operand
#define SetAnimationActive target_0200ee2c
#define IsObjectRuleSlotUsed target_02030a34
#define IsNewRuleLocked target_022063dc
#define IsRuleLocked target_022064a0
#define SetEntryAnimation target_02011960
#define gSaveManagerHigh target_021cad24
#define gEditLock target_021a2c24
#define CloseControlIfOpen target_0200e4a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern u8 gSaveManagerHigh[];
extern s32 gEditLock;   /* edit permission (EDIT_SESSION_LESSON in a lesson) */
s32 IsObjectRuleSlotUsed(void *game, s32 object, s32 rule);
/* The lock tests return 1 when the part may NOT be edited. */
s32 IsNewRuleLocked(MicrogameEditor *);
s32 IsRuleLocked(MicrogameEditor *, s32 object, s32 rule);
void CloseControlIfOpen(EditorControl *);
void SetAnimationActive(EditorControl *, s32);
void SetEntryAnimation(EditorControl *, s32, s32);

/* The game being edited; addressed from 021cad24 like the retail code. */
#define EDITED_GAME (*(void **)(gSaveManagerHigh + 0xB2C))
#define TOOLBAR(i) controls2AC8[i]
#define RULE_CURSOR ruleButtons[6]

/* Updates the toolbar for the selected rule of the selected object:
 * enables [2]; [3] is active when the rule slot is used, [6] when it is
 * used and not locked, [7] when it is locked (the rule's lock test), [8]
 * when it is unused and editing is not locked, [9] never (and is closed if
 * open), [19] when used, not rule 0, not locked and not a lesson. Unless
 * editing is locked: [20] when the rule can move earlier (rule >= 2 and
 * it or the one before is used), [21] when it can move later (rule 1-4
 * and it or the one after is used), [22] when rule 1-4 is used and the one
 * after is not. Resets the animations of [19] and the rule cursor. */
void RefreshObjectSlotEditButtons(MicrogameEditor *editor) {
    void *game;
    s32 used;
    s32 canEarlier;
    s32 canLater;
    s32 lastUsed;
    s32 unused;
    s32 active;
    s32 inRange;
    s32 inRange2;
    s32 rule;

    editor->TOOLBAR(2).inputFlags = (editor->TOOLBAR(2).inputFlags & ~CONTROL_ENABLED) | CONTROL_ENABLED;
    game = EDITED_GAME;
    if (IsObjectRuleSlotUsed(game, (s32) editor->object, editor->rule) == 0) {
        unused = 1;
    } else {
        unused = 0;
    }
    if (unused == 0) {
        used = 1;
    } else {
        used = 0;
    }
    SetAnimationActive(&editor->TOOLBAR(3), used);
    if ((used != 0) && (IsRuleLocked(editor, (s32) editor->object, editor->rule) == 0)) {
        active = 1;
    } else {
        active = 0;
    }
    SetAnimationActive(&editor->TOOLBAR(6), active);
    SetAnimationActive(&editor->TOOLBAR(7), IsRuleLocked(editor, (s32) editor->object, editor->rule));
    if ((unused != 0) && (IsNewRuleLocked(editor) == 0)) {
        active = 1;
    } else {
        active = 0;
    }
    SetAnimationActive(&editor->TOOLBAR(8), active);
    SetAnimationActive(&editor->TOOLBAR(9), 0);
    if ((used != 0) && (editor->rule != 0) && (IsNewRuleLocked(editor) == 0) && (gEditLock != EDIT_SESSION_LESSON)) {
        active = 1;
    } else {
        active = 0;
    }
    SetAnimationActive(&editor->TOOLBAR(19), active);
    SetEntryAnimation(&editor->TOOLBAR(19), 0, 0);
    rule = editor->rule;
    canEarlier = 0;
    if ((rule >= 2) && ((IsObjectRuleSlotUsed(game, (s32) editor->object, rule) != 0) || (IsObjectRuleSlotUsed(game, (s32) editor->object, editor->rule - 1) != 0))) {
        canEarlier = 1;
    }

    /* The range tests below go through a flag; testing the range in the
     * same condition compiles differently. */
    canLater = 0;
    inRange = 0;
    rule = editor->rule;
    if ((rule >= 1) && (rule <= 4)) {
        inRange = 1;
    }
    if ((inRange != 0) && ((IsObjectRuleSlotUsed(game, (s32) editor->object, rule) != 0) || (IsObjectRuleSlotUsed(game, (s32) editor->object, editor->rule + 1) != 0))) {
        canLater = 1;
    }

    lastUsed = 0;
    inRange2 = 0;
    rule = editor->rule;
    if ((rule >= 1) && (rule <= 4)) {
        inRange2 = 1;
    }
    if ((inRange2 != 0) && (IsObjectRuleSlotUsed(game, (s32) editor->object, rule) != 0) && (IsObjectRuleSlotUsed(game, (s32) editor->object, editor->rule + 1) == 0)) {
        lastUsed = 1;
    }
    if ((IsNewRuleLocked(editor) == 0) && (canEarlier != 0)) {
        active = 1;
    } else {
        active = 0;
    }
    SetAnimationActive(&editor->TOOLBAR(20), active);
    if ((IsNewRuleLocked(editor) == 0) && (canLater != 0)) {
        active = 1;
    } else {
        active = 0;
    }
    SetAnimationActive(&editor->TOOLBAR(21), active);
    if ((IsNewRuleLocked(editor) == 0) && (lastUsed != 0)) {
        active = 1;
    } else {
        active = 0;
    }
    SetAnimationActive(&editor->TOOLBAR(22), active);
    CloseControlIfOpen(&editor->TOOLBAR(9));
    SetEntryAnimation(&editor->RULE_CURSOR, 0, 0);
}
