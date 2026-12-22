#include "wwdiy/comic_player.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"

extern unsigned short gComicStartJingles[COMIC_JINGLES];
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
