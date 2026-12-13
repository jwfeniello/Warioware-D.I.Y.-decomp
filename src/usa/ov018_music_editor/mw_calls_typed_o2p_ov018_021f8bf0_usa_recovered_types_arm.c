/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSongGeneratorOptionButton1 ov018_021f8bf0_usa_recovered_types
#define SetEntryAnimation target_02011960_a3
#define PlaySoundEffect target_02005ba4_a2
#define MoveSpriteToObjectPos target_0200f144_a4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern void PlaySoundEffect(void *, int);
extern void MoveSpriteToObjectPos(MusicWidget *, MusicWidget *, unsigned short, int);
extern void SetEntryAnimation(MusicWidget *, int, int);

/* Option button handler of the song generator's first option prompt (random or chosen): if
 * `button` is not the chosen option, gives the old option its normal
 * animation (animBase) and `button` the highlighted one (animBase + 1),
 * stores its value as the choice in the cursor randomOptions[2], slides the
 * cursor onto it and plays sound 14. */
void SelectSongGeneratorOptionButton1(SongGeneratorPanel *panel, MusicWidget *button)

{
  if (panel->randomOptions[2].value == button->value) {
    return;
  }
  SetEntryAnimation(&panel->randomOptions[panel->randomOptions[2].value], 0, panel->animBase);
  SetEntryAnimation(&panel->randomOptions[button->value], 0, panel->animBase + 1);
  panel->randomOptions[2].value = button->value;
  MoveSpriteToObjectPos(&panel->randomOptions[2], button, 8, 4);
  PlaySoundEffect(&panel->sound, 14);
}
