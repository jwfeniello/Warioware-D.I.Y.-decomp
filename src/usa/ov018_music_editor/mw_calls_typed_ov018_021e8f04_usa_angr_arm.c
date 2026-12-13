/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartKeyboardTouch ov018_021e8f04_usa_angr
#define PlayTouchedKeyboardNote target_021e8f2c
/* NAMES END */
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
