/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressLessonExitButton ov019_021e33f8_usa_scene_pairs
#define gMicrogameEditorCallbacks target_0220b5e0
#define GetMessageString target_0200c3cc_a4
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define gCompanyDojoResult target_021a2b62
#define SetEditorPanelInputDisabled target_021e31d0_a4
#define ShowSizedPromptChoice2 target_02038a28
#define IsEditedGameComplete target_02206b60
#define ShowButtonStateAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/microgame_editor.h"

extern EditorCallback gNoCallback;   /* the empty callback */
/* The editor's member callbacks (EditorCallbacks in rule_editor.h). */
extern EditorCallback gMicrogameEditorCallbacks[];
extern s32 gMessageBank;
extern s8 gCompanyDojoResult;
/* func_ov019_02206b60: probably returns 1 when the game can be finished
 * (no rule part left disabled; see the renames file). */
s32 IsEditedGameComplete();
s8 *  GetMessageString(void *, s32, s32, s32);
/* SetEditorPanelInputDisabled under two link names: ..._a4 with four
 * arguments and target_021e31d0 with two. */
void  SetEditorPanelInputDisabled(void *, s32, s32, s32);
void ShowButtonStateAndPlaySound();
void ShowSizedPromptChoice2();
void target_021e31d0();

/* Touch handler of the prompt button that also checks the game: animates
 * the button with a sound (pressed state from func_ov019_02206b60), blocks
 * the panels and shows a two-answer prompt on tilemap 9: when the check
 * fails, sets data_021a2b62 to 2 and asks message 0x140056 ("Exit
 * from AI Assembly?") with callbacks 156 (InitEditorLayout) and 138
 * (CallWithFlagFalse); otherwise asks 0x140057 ("Submit answer?") with callbacks 137 (InitEditorLayout) and 50 (CallWithFlagFalse).
 * As in PressEditorExitButton, each callback's this adjustment is
 * reduced by 0x70, and GetMessageString's last two arguments repeat values
 * computed just before. */
void PressLessonExitButton(MicrogameEditor *editor, void *button) {
    EditorCallback first2;
    EditorCallback second2;
    EditorCallback first;
    EditorCallback second;
    s32 adjust;
    s32 complete;
    s8 *message;

    complete = IsEditedGameComplete(editor);
    ShowButtonStateAndPlaySound(editor, button, complete, 1, 0);
    if (complete == 0) {
        gCompanyDojoResult = 2;
        SetEditorPanelInputDisabled(editor, 1, (s32) &gCompanyDojoResult, 2);
        second2.words[0] = gMicrogameEditorCallbacks[138].words[0];
        second2.words[1] = gMicrogameEditorCallbacks[138].words[1] - 0x70;
        first2.words[0] = gMicrogameEditorCallbacks[156].words[0];
        adjust = gMicrogameEditorCallbacks[156].words[1] - 0x70;
        first2.words[1] = adjust;
        message = GetMessageString(&gMessageBank, 0x140056, adjust, gMicrogameEditorCallbacks[156].words[0]);
        ShowSizedPromptChoice2(editor, editor->tilemaps[9], (s32) message, 0x280, first2, second2, gNoCallback);
        return;
    }
    target_021e31d0(editor, 1);
    second.words[0] = gMicrogameEditorCallbacks[50].words[0];
    second.words[1] = gMicrogameEditorCallbacks[50].words[1] - 0x70;
    first.words[0] = gMicrogameEditorCallbacks[137].words[0];
    adjust = gMicrogameEditorCallbacks[137].words[1] - 0x70;
    first.words[1] = adjust;
    message = GetMessageString(&gMessageBank, 0x140057, adjust, gMicrogameEditorCallbacks[137].words[0]);
    ShowSizedPromptChoice2(editor, editor->tilemaps[9], (s32) message, 0x280, first, second, gNoCallback);
}
