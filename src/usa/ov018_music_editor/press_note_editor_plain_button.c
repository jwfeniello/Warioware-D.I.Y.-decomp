typedef unsigned int u32;
#include "wwdiy/music_editor.h"

 ShowButtonStateAndPlaySound();

/* Button handler that only plays the button press animation and sound. */
void PressNoteEditorPlainButton(NoteEditor *editor, MusicWidget *button) {
    ShowButtonStateAndPlaySound(editor, button, 0U, 1, 0);
}

