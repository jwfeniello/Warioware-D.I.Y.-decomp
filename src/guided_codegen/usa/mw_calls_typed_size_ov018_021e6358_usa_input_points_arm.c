/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleMusicPromptButtonYes ov018_021e6358_usa_input_points
#define gKeyInput target_020c975c
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

/* Input state: keys at +8 are read only while the byte at +0x78 is set. */
extern u8 gKeyInput[];
extern MusicCallback target_02207820[]; /* member-function table */
extern void ActivateButtonAndPlaySound(), AnimatePromptTextFromTable();

/* DS key bits. */
#define KEY_A 0x1
#define KEY_RIGHT 0x10
#define KEY_LEFT 0x20
#define KEY_Y 0x800

/* Touch handler of the "Yes" button of a music editor prompt; ignored
 * while A, Right, Left or Y is pressed. Presses the button, gives it
 * table entry 36 as its callback6C and gives the scene entry 35 as
 * its callback94 (both as handlers of the base class at 0x38). */
void HandleMusicPromptButtonYes(NoteEditor *editor, MusicWidget *button) {
    MusicCallback first, second;
    u32 keys = gKeyInput[0x78] ? *(u32 *)(gKeyInput + 8) : 0;
    if ((keys & KEY_RIGHT) || (keys & KEY_A) || (keys & KEY_LEFT) || (keys & KEY_Y))
        return;
    ActivateButtonAndPlaySound(editor, button, 1, 1, 1);
    AnimatePromptTextFromTable(editor, button, 0, 0);
    first.word[0] = target_02207820[36].word[0];
    first.word[1] = target_02207820[36].word[1] - 112;
    button->callback6C = first;
    second.word[0] = target_02207820[35].word[0];
    second.word[1] = target_02207820[35].word[1] - 112;
    editor->callback94 = second;
}
