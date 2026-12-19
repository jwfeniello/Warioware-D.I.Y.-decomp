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
    case EDITOR_START_ART:
        return &editor->artPanel;
    case EDITOR_START_ART_PLAYBACK:
        return &editor->artPlaybackPanel;
    case EDITOR_START_PLACE_KIND:
        return &editor->rowPanel;
    case EDITOR_START_POINT_OR_AREA:
        return &editor->rowPanel;
    case EDITOR_START_OVERLAP:
        return &editor->rowPanel;
    case EDITOR_START_POINT:
        return &editor->positionPanel;
    case EDITOR_START_AREA:
        return &editor->areaPanel;
    case EDITOR_START_ATTACH_OBJECT:
        return &editor->objectPanel;
    case EDITOR_START_ATTACH_POINT:
        return &editor->positionPanel;
    case EDITOR_START_CONFIRM:
        return &editor->confirmPanel;
    case EDITOR_RULE_ITEM:
        return &editor->ruleItemPanel;
    case EDITOR_PICK_CONDITION:
        return &editor->optionPanel;
    case EDITOR_TAP_TARGET:
        return &editor->rowPanel;
    case EDITOR_TIME_KIND:
        return &editor->rowPanel;
    case EDITOR_TIME:
        if (ClampUnsigned_021e389c(ReadRuleBits((s32) &editor->editingRule.conditions[editor->conditionIndex], 4, 8), 0U, 1U) == 0) {
            panel = &editor->timePanel;
        } else {
            panel = &editor->timeRangePanel;
        }
        return panel;
    case EDITOR_CONTACT_KIND:
        return &editor->rowPanel;
    case EDITOR_TOUCH_SHAPE:
        return &editor->rowPanel;
    case EDITOR_OVERLAP_SHAPE:
        return &editor->rowPanel;
    case EDITOR_CONTACT_OBJECT:
        return &editor->objectPanel;
    case EDITOR_CONTACT_AREA:
        return &editor->areaPanel;
    case EDITOR_SWITCH_OBJECT:
        return &editor->objectPanel;
    case EDITOR_SWITCH_TEST:
        return &editor->rowPanel;
    case EDITOR_ART_TEST:
        return &editor->rowPanel;
    case EDITOR_ART_TEST_ART:
        return &editor->artPanel;
    case EDITOR_OUTCOME_TEST:
        return &editor->optionPanel;
    case EDITOR_EDIT_CONDITION:
        return &editor->confirmPanel;
    case EDITOR_PICK_ACTION:
        return &editor->optionPanel;
    case EDITOR_TRAVEL_TYPE:
        return &editor->optionPanel;
    case EDITOR_GO_START_KIND:
        return &editor->rowPanel;
    case EDITOR_GO_START_POINT_OR_OBJECT:
        return &editor->rowPanel;
    case EDITOR_GO_START_POINT:
        return &editor->positionPanel;
    case EDITOR_GO_START_OBJECT:
        return &editor->objectPanel;
    case EDITOR_GO_START_OBJECT_POINT:
        return &editor->positionPanel;
    case EDITOR_GO_DIRECTION_KIND:
        return &editor->rowPanel;
    case EDITOR_GO_TARGET_POINT:
        return &editor->positionPanel;
    case EDITOR_GO_DIRECTION:
        return &editor->directionPanel;
    case EDITOR_GO_SPEED:
        return &editor->speedPanel;
    case EDITOR_JUMP_KIND:
        return &editor->rowPanel;
    case EDITOR_JUMP_POINT_OR_AREA:
        return &editor->rowPanel;
    case EDITOR_JUMP_OVERLAP:
        return &editor->rowPanel;
    case EDITOR_JUMP_POINT:
        return &editor->positionPanel;
    case EDITOR_JUMP_AREA:
        return &editor->areaPanel;
    case EDITOR_JUMP_OBJECT:
        return &editor->objectPanel;
    case EDITOR_JUMP_OBJECT_POINT:
        return &editor->positionPanel;
    case EDITOR_SWAP_OBJECT:
        return &editor->objectPanel;
    case EDITOR_ROAM_STYLE:
        return &editor->optionPanel;
    case EDITOR_ROAM_OVERLAP:
        return &editor->rowPanel;
    case EDITOR_ROAM_AREA:
        return &editor->areaPanel;
    case EDITOR_ROAM_SPEED:
        return &editor->speedPanel;
    case EDITOR_TARGET_OBJECT:
        return &editor->objectPanel;
    case EDITOR_TARGET_OBJECT_POINT:
        return &editor->positionPanel;
    case EDITOR_TARGET_SPEED:
        return &editor->speedPanel;
    case EDITOR_SWITCH_ACTION:
        return &editor->rowPanel;
    case EDITOR_ART_ACTION:
        return &editor->rowPanel;
    case EDITOR_ART_ACTION_ART:
        return &editor->artPanel;
    case EDITOR_ART_ACTION_PLAYBACK:
        return &editor->artPlaybackPanel;
    case EDITOR_SOUND_CATEGORY:
        return &editor->optionPanel;
    case EDITOR_SOUND:
        return &editor->optionPanel;
    case EDITOR_STAGE_EFFECT:
        return &editor->optionPanel;
    case EDITOR_EDIT_ACTION:
        return &editor->confirmPanel;
    case EDITOR_WIN_CONDITION:
        return &editor->ruleItemPanel;
    case EDITOR_PICK_WIN_CONDITION:
        return &editor->objectPanel;
    case EDITOR_WIN_SWITCH_TEST:
        return &editor->rowPanel;
    case EDITOR_EDIT_WIN_CONDITION:
        return &editor->confirmPanel;
    default:
    case EDITOR_OBJECT_RULE:
    case EDITOR_LAYER_ORDER:
    case EDITOR_ASK_ACTION:
    case EDITOR_WIN_GROUP:
        return NULL;
    }
}

