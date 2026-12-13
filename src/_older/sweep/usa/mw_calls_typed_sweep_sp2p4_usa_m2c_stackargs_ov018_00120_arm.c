/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowDrawnNoteLabel ov018_021eb22c_usa_m2c_stackargs_sweep_sp2p4_byte
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned long long u64;
#include "wwdiy/music_editor.h"

/* target_020b3f68 is _s32_div_f, which returns the quotient in r0 and the
 * remainder in r1; this takes the remainder with the same call. */
#define REMAINDER(value, divisor) ((u32)((u64)target_020b3f68_pair((value), (divisor)) >> 32))

extern u64 target_020b3f68_pair();
void SetSpriteAnimationIndex(void *, s16);
void SetControlVisibility(void *, s32);

/* Shows the note label noteLabel over the sprite being drawn, with
 * animation 0x124 + (note + 7) % 12, which is probably the note's name
 * within the octave. */
void ShowDrawnNoteLabel(NoteEditor *editor, s32 note) {
    SetSpriteAnimationIndex(editor->noteLabel.image, (s16) (REMAINDER(note + 7, 12) + 0x124));
    SetControlVisibility(&editor->noteLabel, 1);
    editor->noteLabel.x = (s16) (editor->noteSpriteList.x + editor->drawSprite->x);
    editor->noteLabel.y = (s16) (editor->noteSpriteList.y + editor->drawSprite->y);
}
