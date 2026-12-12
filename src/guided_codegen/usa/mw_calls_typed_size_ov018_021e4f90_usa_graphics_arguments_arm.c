/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSoundEditorPromptWindow ov018_021e4f90_usa_graphics_arguments
#define gNoCallback target_020bfc00
#define GetMessageString target_0200c3cc_a4
#define gMessageBank target_021a2760
#define gEditLock target_021a2c24
#define SetControlVisibility target_0200ea20
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptPositions_02038a28 target_02038a28
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define StopPlaybackAndShowControl target_021e7670
#define LoadUpperScoreBackground target_021ea640
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"

extern MusicCallback gNoCallback; /* empty callback */
extern MusicCallback target_02207820[]; /* member-function table */
extern s32 gMessageBank;
extern s32 gEditLock; /* edit lock, MUSIC_EDIT_* */
/* Declared with four parameters: the call passes the values left in r2
 * and r3 as well (GetMessageString in the names block). */
s8 *  GetMessageString(s32 *, s32, s32, s32);
void SetControlVisibility();
void ActivateButtonAndPlaySound();
void ConfigurePromptPositions_02038a28();
void SetSoundEditorPanelFlags_021e6f48();
void StopPlaybackAndShowControl();
void LoadUpperScoreBackground();

/* Button handler: clears callback94 and, while flag2B778 is 0, either
 * stops playback (when editing is locked) or opens a prompt
 * (message 0x120008) in frame images[1] with handlers 54 and 110 from the
 * table, draws its window frame unless the microphone tool is selected,
 * and hides the panel controls and widgets44D4[3]. */
void ShowSoundEditorPromptWindow(NoteEditor *editor, MusicWidget *button) {
    MusicCallback first;
    MusicCallback second;
    s32 adjust;
    s8 *message;

    ActivateButtonAndPlaySound(editor, button, editor->flag2B778, 1, 0);
    editor->callback94 = gNoCallback;
    if (editor->flag2B778 == 0) {
        if (gEditLock == MUSIC_EDIT_LOCKED) {
            StopPlaybackAndShowControl(editor);
            return;
        }
        second.word[0] = target_02207820[110].word[0];
        second.word[1] = target_02207820[110].word[1] - 0x70;
        first.word[0] = target_02207820[54].word[0];
        adjust = target_02207820[54].word[1] - 0x70;
        first.word[1] = adjust;
        message = GetMessageString(&gMessageBank, 0x120008, adjust, target_02207820[54].word[0]);
        ConfigurePromptPositions_02038a28(editor, &editor->images[1], (s32) message, 0x300, first, second, gNoCallback);
        if (editor->toolGroup.selected != NOTE_TOOL_MICROPHONE) {
            LoadUpperScoreBackground(editor);
        }
        SetSoundEditorPanelFlags_021e6f48(editor, 1);
        SetControlVisibility(&editor->widgets44D4[3], 0);
    }
}
