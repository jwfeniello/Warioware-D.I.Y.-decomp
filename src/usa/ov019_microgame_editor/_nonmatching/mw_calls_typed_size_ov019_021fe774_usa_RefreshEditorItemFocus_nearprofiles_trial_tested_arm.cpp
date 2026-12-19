/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RedrawEditorOptionButtons ov019_021fe774_usa_RefreshEditorItemFocus_v0
#define DrawOptionButtonLabels target_021f6c60
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define LoadEditorModePanelTilemapC target_021f7f14
#define LoadEditorModePanelTilemapB target_021f7e8c
#define DrawRuleIconSlotsTilemap target_021f7dc0
#define DrawEditorOptionCaption target_021fe924
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern "C" {
int ReadRuleBits(void *bits, int first, int count),
    ClampUnsigned_021e389c(int value, int minimum, int maximum);
void DrawOptionButtonLabels(MicrogameEditor *, int count, int firstMessage, u8 *flags),
    LoadEditorModePanelTilemapC(MicrogameEditor *), LoadEditorModePanelTilemapB(MicrogameEditor *),
    DrawRuleIconSlotsTilemap(MicrogameEditor *, int count, u8 *flags),
    DrawEditorOptionCaption(MicrogameEditor *, int count);
}

/* The flags byte of a control (CONTROL_VISIBLE, CONTROL_BUSY). */
struct ControlFlagBits {
    unsigned char bits0 : 3, visible : 1, bits4 : 3, busy : 1;
};
#define CONTROL_FLAGS(control) ((ControlFlagBits *)&(control)->flags)

#define OPTION_BUTTONS 10

/* The first button's label in each state that asks with option buttons; the
 * other labels are the messages after it. */
#define MSG_CONDITION_KINDS 0x14014A  /* "Tap" ... */
#define MSG_OUTCOME_TESTS 0x140174    /* "Win" ... */
#define MSG_ACTION_KINDS 0x14009C     /* "Travel", "Switch", "Lose", "Art", ... */
#define MSG_TRAVEL_TYPES 0x1400E3     /* "Go straight" ... */
#define MSG_ROAM_STYLES 0x1400ED      /* "Wiggle", "Insect", "Reflect", "Bounce" */
#define MSG_SOUND_CATEGORIES 0x1400FA /* "Action", "Computer", "Sports", ... */
#define MSG_SOUNDS 0x140102           /* "Explosion" ...: eight per category */
#define MSG_STAGE_EFFECTS 0x1400AC    /* "Flash", "Shake", "Confetti", "Freeze" */
#define SOUNDS_PER_CATEGORY 8
/* The category of a sound action: bits 4-11. */
#define SOUND_CATEGORY_BIT 4
#define SOUND_CATEGORY_WIDTH 8
#define LAST_SOUND_CATEGORY 7

/* Redraws the option buttons of the question being asked on the bottom
 * screen: their labels (by the editor state), the panel picture for the
 * number of buttons shown (its own one for ten and for eight, else the six
 * slots filled in as needed) and, unless all ten are shown, the caption.
 * Buttons with CONTROL_BUSY get the normal label colour, the others the
 * dim one (DrawOptionButtonLabels). */
extern "C" void RedrawEditorOptionButtons(MicrogameEditor *editor) {
    u8 busy[OPTION_BUTTONS];
    int shown = 0;
    for (int i = 0; i < OPTION_BUTTONS; i++) {
        EditorControl *button = &editor->optionButtons[i];
        busy[i] = CONTROL_FLAGS(button)->busy ? 1 : 0;
        if (CONTROL_FLAGS(button)->visible)
            shown = i + 1;
    }
    int firstMessage = -1;
    switch (editor->state.current) {
    case EDITOR_PICK_CONDITION:
        firstMessage = MSG_CONDITION_KINDS;
        break;
    case EDITOR_OUTCOME_TEST:
        firstMessage = MSG_OUTCOME_TESTS;
        break;
    case EDITOR_PICK_ACTION:
        firstMessage = MSG_ACTION_KINDS;
        break;
    case EDITOR_TRAVEL_TYPE:
        firstMessage = MSG_TRAVEL_TYPES;
        break;
    case EDITOR_ROAM_STYLE:
        firstMessage = MSG_ROAM_STYLES;
        break;
    case EDITOR_SOUND_CATEGORY:
        firstMessage = MSG_SOUND_CATEGORIES;
        break;
    case EDITOR_SOUND:
        firstMessage =
            MSG_SOUNDS + SOUNDS_PER_CATEGORY *
                             ClampUnsigned_021e389c(
                                 ReadRuleBits(&editor->editingRule.actions[editor->actionIndex],
                                              SOUND_CATEGORY_BIT, SOUND_CATEGORY_WIDTH),
                                 0, LAST_SOUND_CATEGORY);
        break;
    case EDITOR_STAGE_EFFECT:
        firstMessage = MSG_STAGE_EFFECTS;
        break;
    }
    if (shown) {
        DrawOptionButtonLabels(editor, shown, firstMessage, busy);
        if (shown == OPTION_BUTTONS)
            LoadEditorModePanelTilemapC(editor);
        else if (shown == 8)
            LoadEditorModePanelTilemapB(editor);
        else
            DrawRuleIconSlotsTilemap(editor, shown, busy);
        if (shown != OPTION_BUTTONS)
            DrawEditorOptionCaption(editor, shown);
    }
}
