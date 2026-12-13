/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetComicButtonsActive ov028_021df840_usa_ghidra
#define SetMotionReverse target_0200ee2c
#define GetDisplayChild target_0201168c
/* NAMES END */
#include "wwdiy/comic_player.h"

extern void *GetDisplayChild();
extern void SetMotionReverse();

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
