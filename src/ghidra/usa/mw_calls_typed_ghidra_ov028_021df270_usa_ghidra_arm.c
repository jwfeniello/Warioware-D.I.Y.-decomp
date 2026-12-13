/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowNextComicPage ov028_021df270_usa_ghidra
#define SetAnimationActive target_0200ee2c
#define EnableButtonAndRefresh target_0200e47c
#define SetControlVisibility target_0200ea20
#define IsSceneEnabled target_02039dbc
#define PlaySoundIfEnabled target_02005b84
#define PlaySpritePressSound target_021df510
#define DrawComicPanel target_021df540
#define SetComicButtonsActive target_021df840
/* NAMES END */
#include "wwdiy/comic_player.h"

extern int IsSceneEnabled();
extern unsigned short gComicEndJingles[COMIC_JINGLES];
extern void PlaySoundIfEnabled();
extern void EnableButtonAndRefresh();
extern void SetControlVisibility();
extern void SetAnimationActive();
extern void PlaySpritePressSound();
extern void DrawComicPanel();
extern void SetComicButtonsActive();

/* COMIC_STEP_NEXT_PANEL, the press handler of the touch area: plays the
 * sprite's press sound, moves to the next page, hides the title page's
 * controls and draws the panel; after the last panel it plays the
 * closing jingle and enables the buttons. */
void ShowNextComicPage(ComicPlayer *scene, MenuSprite *sprite)

{
  int enabled;

  PlaySpritePressSound(scene, sprite, 0);
  scene->page = scene->page + 1;
  SetControlVisibility(&scene->widget2B20, 0);
  EnableButtonAndRefresh(&scene->widget2B20);
  SetAnimationActive(&scene->widget2B20, 0);
  SetControlVisibility(&scene->titleList, 0);
  EnableButtonAndRefresh(&scene->titleList);
  SetAnimationActive(&scene->titleList, 0);
  if (scene->page < COMIC_PAGES) {
    SetAnimationActive(&scene->list2EC8, 1);
    DrawComicPanel(scene);
    return;
  }
  enabled = IsSceneEnabled();
  if (enabled != 0) {
    PlaySoundIfEnabled((int)scene->sound,
                  (unsigned)*(unsigned short *)((unsigned char *)gComicEndJingles + scene->jingle * 2));
  }
  SetComicButtonsActive(scene, 1);
  return;
}
