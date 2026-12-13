/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideOffscreenParticles ov018_021e9538_usa_ast
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

void SetControlVisibility(void *, s32);

#define PARTICLE_TOP (-32 << 12) /* y = -32 px in 20.12 fixed point */

/* Hides each of the six particles that rose to y <= -32 px, above the top
 * of the screen. */
void HideOffscreenParticles(NoteEditor *editor)
{
  s32 row;
  s32 i;
  row = 0;
  do
  {
    i = 0;
    do
    {
      if (editor->particles[row][i].y <= PARTICLE_TOP)
      {
        SetControlVisibility(&editor->particles[row][i], 0);
      }
      i += 1;
    }
    while (i < 3);
    row += 1;
  }
  while (row < 2);
}
