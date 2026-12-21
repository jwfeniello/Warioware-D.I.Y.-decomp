#include "wwdiy/comic_player.h"

extern int IsSaveFlag2ClearOrEditLocked();
extern unsigned short gComicStartJingles[COMIC_JINGLES];
extern void PlaySoundIfEnabled();
extern void SetMotionReverse();
extern void DrawComicPanel();

/* Starts the comic again from the title page (the replay button):
 * page 0, list2EC8 inactive, and the opening jingle. */
void RestartComic(ComicPlayer *scene)
{
  scene->page = 0;
  DrawComicPanel(scene);
  SetMotionReverse(&scene->list2EC8, 0);
  if ( IsSaveFlag2ClearOrEditLocked() != 0 )
    PlaySoundIfEnabled(scene->sound, gComicStartJingles[scene->jingle]);
}
