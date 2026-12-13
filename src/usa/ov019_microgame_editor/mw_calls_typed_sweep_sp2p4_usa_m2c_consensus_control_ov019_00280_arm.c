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
        return &editor->artPlaybackPanel;
    case 5:
        return &editor->rowPanel;
    case 6:
        return &editor->rowPanel;
    case 7:
        return &editor->rowPanel;
    case 8:
        return &editor->positionPanel;
    case 9:
        return &editor->areaPanel;
    case 10:
        return &editor->objectPanel;
    case 11:
        return &editor->positionPanel;
    case 12:
        return &editor->confirmPanel;
    case EDITOR_RULE_ITEM:
        return &editor->ruleItemPanel;
    case EDITOR_PICK_CONDITION:
        return &editor->optionPanel;
    case 15:
        return &editor->rowPanel;
    case 16:
        return &editor->rowPanel;
    case 17:
        if (ClampUnsigned_021e389c(ReadRuleBits((s32) &editor->editingRule.conditions[editor->conditionIndex], 4, 8), 0U, 1U) == 0) {
            panel = &editor->timePanel;
        } else {
            panel = &editor->timeRangePanel;
        }
        return panel;
    case 18:
        return &editor->rowPanel;
    case 19:
        return &editor->rowPanel;
    case 20:
        return &editor->rowPanel;
    case 21:
        return &editor->objectPanel;
    case 22:
        return &editor->areaPanel;
    case 23:
        return &editor->objectPanel;
    case 24:
        return &editor->rowPanel;
    case 25:
        return &editor->rowPanel;
    case 26:
        return &editor->artPanel;
    case 27:
        return &editor->optionPanel;
    case EDITOR_EDIT_CONDITION:
        return &editor->confirmPanel;
    case EDITOR_PICK_ACTION:
        return &editor->optionPanel;
    case 31:
        return &editor->optionPanel;
    case 32:
        return &editor->rowPanel;
    case 33:
        return &editor->rowPanel;
    case 34:
        return &editor->positionPanel;
    case 35:
        return &editor->objectPanel;
    case 36:
        return &editor->positionPanel;
    case 37:
        return &editor->rowPanel;
    case 38:
        return &editor->positionPanel;
    case 39:
        return &editor->directionPanel;
    case 40:
        return &editor->speedPanel;
    case 41:
        return &editor->rowPanel;
    case 42:
        return &editor->rowPanel;
    case 43:
        return &editor->rowPanel;
    case 44:
        return &editor->positionPanel;
    case 45:
        return &editor->areaPanel;
    case 46:
        return &editor->objectPanel;
    case 47:
        return &editor->positionPanel;
    case 48:
        return &editor->objectPanel;
    case 49:
        return &editor->optionPanel;
    case 50:
        return &editor->rowPanel;
    case 51:
        return &editor->areaPanel;
    case 52:
        return &editor->speedPanel;
    case 53:
        return &editor->objectPanel;
    case 54:
        return &editor->positionPanel;
    case 55:
        return &editor->speedPanel;
    case 56:
        return &editor->rowPanel;
    case 57:
        return &editor->rowPanel;
    case 58:
        return &editor->artPanel;
    case 59:
        return &editor->artPlaybackPanel;
    case 60:
        return &editor->optionPanel;
    case 61:
        return &editor->optionPanel;
    case 62:
        return &editor->optionPanel;
    case EDITOR_EDIT_ACTION:
        return &editor->confirmPanel;
    case EDITOR_WIN_CONDITION:
        return &editor->ruleItemPanel;
    case EDITOR_PICK_WIN_CONDITION:
        return &editor->objectPanel;
    case 67:
        return &editor->rowPanel;
    case EDITOR_EDIT_WIN_CONDITION:
        return &editor->confirmPanel;
    default:
    case EDITOR_OBJECT_RULE:
    case 2:
    case 29:
    case EDITOR_WIN_GROUP:
        return NULL;
    }
}

