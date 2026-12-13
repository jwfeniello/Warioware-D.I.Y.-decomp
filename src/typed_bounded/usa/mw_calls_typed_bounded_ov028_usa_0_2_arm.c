/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartComic ov028_021df3c4_usa_typed_bounded
#define IsSceneEnabled target_02039dbc
#define PlaySoundIfEnabled target_02005b84
#define SetAnimationActive target_0200ee2c
#define DrawComicPanel target_021df540
/* NAMES END */
#include "wwdiy/comic_player.h"

extern int IsSceneEnabled();
extern unsigned short gComicStartJingles[COMIC_JINGLES];
extern void PlaySoundIfEnabled();
extern void SetAnimationActive();
extern void DrawComicPanel();

/* Starts the comic again from the title page (the replay button):
 * page 0, list2EC8 inactive, and the opening jingle. */
void RestartComic(ComicPlayer *scene)
{
  scene->page = 0;
  DrawComicPanel(scene);
  SetAnimationActive(&scene->list2EC8, 0);
  if ( IsSceneEnabled() != 0 )
    PlaySoundIfEnabled(scene->sound, gComicStartJingles[scene->jingle]);
}
