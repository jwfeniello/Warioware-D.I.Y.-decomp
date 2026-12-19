/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPrompt_021e4f78 ov018_021e4f78_usa_m2c
#define ShowButtonStateAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
#include "wwdiy/music_editor.h"

 ShowButtonStateAndPlaySound();

/* Button handler that only plays the button press animation and sound. */
void ShowPrompt_021e4f78(NoteEditor *editor, MusicWidget *button) {
    ShowButtonStateAndPlaySound(editor, button, 0U, 1, 0);
}

