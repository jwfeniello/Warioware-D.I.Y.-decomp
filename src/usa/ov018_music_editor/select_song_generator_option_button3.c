typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern void PlaySoundEffect(void *, int);
extern void MoveDisplayObjectToObject(MusicWidget *, MusicWidget *, unsigned short, int);
extern void SetEntryAnimation(MusicWidget *, int, int);

/* Option button handler of the song generator's third option prompt (the style): if
 * `button` is not the chosen option, gives the old option its normal
 * animation (animBase) and `button` the highlighted one (animBase + 1),
 * stores its value as the choice in the cursor styleOptions[6], slides the
 * cursor onto it and plays sound 14. */
void SelectSongGeneratorOptionButton3(SongGeneratorPanel *panel, MusicWidget *button)

{
  if (panel->styleOptions[6].value == button->value) {
    return;
  }
  SetEntryAnimation(&panel->styleOptions[panel->styleOptions[6].value], 0, panel->animBase);
  SetEntryAnimation(&panel->styleOptions[button->value], 0, panel->animBase + 1);
  panel->styleOptions[6].value = button->value;
  MoveDisplayObjectToObject(&panel->styleOptions[6], button, 8, 4);
  PlaySoundEffect(&panel->sound, 14);
}
