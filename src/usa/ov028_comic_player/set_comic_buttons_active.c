#include "wwdiy/comic_player.h"
#include "wwdiy/decls/main_graphics.h"

extern void *GetDisplayChild();

/* Calls SetMotionReverse(entry, active) on every entry of buttonList. */
void SetComicButtonsActive(ComicPlayer *scene, int active)

{
  void *entry;
  unsigned i;

  for (i = 0; i < *(unsigned *)((unsigned char *)&scene->buttonList + COMIC_BUTTON_COUNT); i = i + 1) {
    entry = GetDisplayChild(&scene->buttonList, i);
    SetMotionReverse(entry, active);
  }
  return;
}
