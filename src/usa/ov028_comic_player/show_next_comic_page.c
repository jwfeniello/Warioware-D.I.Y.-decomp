#include "wwdiy/comic_player.h"

extern int IsSaveFlag2ClearOrEditLocked();
extern unsigned short gComicEndJingles[COMIC_JINGLES];
extern void PlaySoundIfEnabled();
extern void JumpObjectMotionToStart();
extern void SetControlVisibility();
extern void SetMotionReverse();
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
  JumpObjectMotionToStart(&scene->widget2B20);
  SetMotionReverse(&scene->widget2B20, 0);
  SetControlVisibility(&scene->titleList, 0);
  JumpObjectMotionToStart(&scene->titleList);
  SetMotionReverse(&scene->titleList, 0);
  if (scene->page < COMIC_PAGES) {
    SetMotionReverse(&scene->list2EC8, 1);
    DrawComicPanel(scene);
    return;
  }
  enabled = IsSaveFlag2ClearOrEditLocked();
  if (enabled != 0) {
    PlaySoundIfEnabled((int)scene->sound,
                  (unsigned)*(unsigned short *)((unsigned char *)gComicEndJingles + scene->jingle * 2));
  }
  SetComicButtonsActive(scene, 1);
  return;
}
