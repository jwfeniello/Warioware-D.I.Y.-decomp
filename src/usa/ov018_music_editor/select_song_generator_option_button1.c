typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern void PlaySoundEffect(void *, int);
extern void MoveDisplayObjectToObject(MusicWidget *, MusicWidget *, unsigned short, int);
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
  MoveDisplayObjectToObject(&panel->randomOptions[2], button, 8, 4);
  PlaySoundEffect(&panel->sound, 14);
}
