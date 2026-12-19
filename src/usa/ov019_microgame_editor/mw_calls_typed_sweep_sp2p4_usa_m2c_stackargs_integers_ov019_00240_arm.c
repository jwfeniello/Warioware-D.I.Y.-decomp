/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawEditorOptionCaption ov019_021fe924_usa_m2c_stackargs_integers_sweep_sp2p4_boolean
#define DrawSceneMessage_021f884c target_021f884c
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define FillTilemapSequence target_02009770
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern u8 target_021a0b0c[];   /* second main-screen tile layer */
u32 ReadRuleBits(void *, s32, s32);
u32 ClampUnsigned_021e389c(u32, u32, u32);
void FillTilemapSequence(void *, u32, s32, u16, u32, u32);
void DrawSceneMessage_021f884c(MicrogameEditor *, s32, s32);

/* First message of each list of option captions. */
#define MESSAGE_CAPTIONS 0x150000

/* Draws the caption of the highlighted option (pickedOption) of the current
 * option panel: the message is the panel's first caption plus the option;
 * in state EDITOR_SOUND the captions come in lists of 8, one list per value of bits
 * 4-11 of the action being edited (clamped to 0-7). Then places the
 * caption's 24 x 6 tile block (tiles from 0x231, palette 13) at column 4,
 * row 15, or row 17 and with the text one pixel higher when
 * `shownOptions` (the number of option buttons shown) is 8. */
void DrawEditorOptionCaption(MicrogameEditor *editor, s32 shownOptions) {
    s32 state;
    s32 row;
    s32 eightOptions;

    state = editor->state.current;
    eightOptions = shownOptions == 8;
    switch (state) {
    case EDITOR_PICK_CONDITION:
        DrawSceneMessage_021f884c(editor, editor->pickedOption + MESSAGE_CAPTIONS + 0xCA, eightOptions);
        break;
    case EDITOR_OUTCOME_TEST:
        DrawSceneMessage_021f884c(editor, editor->pickedOption + MESSAGE_CAPTIONS + 0xBA, eightOptions);
        break;
    case EDITOR_PICK_ACTION:
        DrawSceneMessage_021f884c(editor, editor->pickedOption + MESSAGE_CAPTIONS + 0xAC, eightOptions);
        break;
    case EDITOR_TRAVEL_TYPE:
        DrawSceneMessage_021f884c(editor, editor->pickedOption + MESSAGE_CAPTIONS + 0x54, eightOptions);
        break;
    case EDITOR_ROAM_STYLE:
        DrawSceneMessage_021f884c(editor, editor->pickedOption + MESSAGE_CAPTIONS + 0x5C, eightOptions);
        break;
    case EDITOR_SOUND_CATEGORY:
        DrawSceneMessage_021f884c(editor, editor->pickedOption + MESSAGE_CAPTIONS + 0x62, eightOptions);
        break;
    case EDITOR_SOUND:
        DrawSceneMessage_021f884c(editor, editor->pickedOption + ((ClampUnsigned_021e389c(ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], 4, 8), 0, 7) * 8) + MESSAGE_CAPTIONS + 0x6A), eightOptions);
        break;
    case EDITOR_STAGE_EFFECT:
        DrawSceneMessage_021f884c(editor, editor->pickedOption + MESSAGE_CAPTIONS + 0x41, eightOptions);
        break;
    }
    if (eightOptions != 0) {
        row = 17;
    } else {
        row = 15;
    }
    FillTilemapSequence(target_021a0b0c, 4, row, 0xD231, 24, 6);
}
