/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetEditorModePanel ov019_022059e8_usa_m2c_consensus_control_sweep_sp2p4_default_last_5
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
#include "wwdiy/microgame_editor.h"
#define NULL 0

u32 ReadRuleBits(s32, s32, s32);
u32 ClampUnsigned_021e389c(u32, u32, u32);

/* Returns the panel shown in the current state, or NULL. In state 17 the
 * panel depends on bits 4-11 of the condition being edited, clamped to 0-1:
 * panel 0x1C450 for 0, panel 0x1D460 otherwise. */
void * GetEditorModePanel(MicrogameEditor *editor) {
    void *panel;

    switch ((u32) editor->state.current) {
    case EDITOR_TOP:
    case 3:
        return &editor->artPanel;
    case 4:
        return &editor->panel1B518;
    case 5:
        return &editor->panel17868;
    case 6:
        return &editor->panel17868;
    case 7:
        return &editor->panel17868;
    case 8:
        return &editor->panel1EDE8;
    case 9:
        return &editor->panel1F540;
    case 10:
        return &editor->objectPanel;
    case 11:
        return &editor->panel1EDE8;
    case 12:
        return &editor->panel215A0;
    case EDITOR_RULE_ITEM:
        return &editor->ruleItemPanel;
    case EDITOR_PICK_CONDITION:
        return &editor->panel167C0;
    case 15:
        return &editor->panel17868;
    case 16:
        return &editor->panel17868;
    case 17:
        if (ClampUnsigned_021e389c(ReadRuleBits((s32) &editor->editingRule.conditions[editor->conditionIndex], 4, 8), 0U, 1U) == 0) {
            panel = &editor->panel1C450;
        } else {
            panel = &editor->panel1D460;
        }
        return panel;
    case 18:
        return &editor->panel17868;
    case 19:
        return &editor->panel17868;
    case 20:
        return &editor->panel17868;
    case 21:
        return &editor->objectPanel;
    case 22:
        return &editor->panel1F540;
    case 23:
        return &editor->objectPanel;
    case 24:
        return &editor->panel17868;
    case 25:
        return &editor->panel17868;
    case 26:
        return &editor->artPanel;
    case 27:
        return &editor->panel167C0;
    case EDITOR_EDIT_CONDITION:
        return &editor->panel215A0;
    case EDITOR_PICK_ACTION:
        return &editor->panel167C0;
    case 31:
        return &editor->panel167C0;
    case 32:
        return &editor->panel17868;
    case 33:
        return &editor->panel17868;
    case 34:
        return &editor->panel1EDE8;
    case 35:
        return &editor->objectPanel;
    case 36:
        return &editor->panel1EDE8;
    case 37:
        return &editor->panel17868;
    case 38:
        return &editor->panel1EDE8;
    case 39:
        return &editor->panel1F788;
    case 40:
        return &editor->panel20948;
    case 41:
        return &editor->panel17868;
    case 42:
        return &editor->panel17868;
    case 43:
        return &editor->panel17868;
    case 44:
        return &editor->panel1EDE8;
    case 45:
        return &editor->panel1F540;
    case 46:
        return &editor->objectPanel;
    case 47:
        return &editor->panel1EDE8;
    case 48:
        return &editor->objectPanel;
    case 49:
        return &editor->panel167C0;
    case 50:
        return &editor->panel17868;
    case 51:
        return &editor->panel1F540;
    case 52:
        return &editor->panel20948;
    case 53:
        return &editor->objectPanel;
    case 54:
        return &editor->panel1EDE8;
    case 55:
        return &editor->panel20948;
    case 56:
        return &editor->panel17868;
    case 57:
        return &editor->panel17868;
    case 58:
        return &editor->artPanel;
    case 59:
        return &editor->panel1B518;
    case 60:
        return &editor->panel167C0;
    case 61:
        return &editor->panel167C0;
    case 62:
        return &editor->panel167C0;
    case EDITOR_EDIT_ACTION:
        return &editor->panel215A0;
    case EDITOR_WIN_CONDITION:
        return &editor->ruleItemPanel;
    case EDITOR_PICK_WIN_CONDITION:
        return &editor->objectPanel;
    case 67:
        return &editor->panel17868;
    case EDITOR_EDIT_WIN_CONDITION:
        return &editor->panel215A0;
    default:
    case EDITOR_OBJECT_RULE:
    case 2:
    case 29:
    case EDITOR_WIN_GROUP:
        return NULL;
    }
}

