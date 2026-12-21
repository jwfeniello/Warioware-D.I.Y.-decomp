typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern void PlayTouchedKeyboardNote(NoteEditor *, MusicWidget *);

/* Probably the touch-down handler of the keyboard: forgets the last played
 * key (lastTouchedNote = -1) so that PlayTouchedKeyboardNote plays the
 * touched key even if it was the last one. */
void StartKeyboardTouch(NoteEditor *editor, MusicWidget *keyboard)
{
    editor->lastTouchedNote = -1;
    PlayTouchedKeyboardNote(editor, keyboard);
}
