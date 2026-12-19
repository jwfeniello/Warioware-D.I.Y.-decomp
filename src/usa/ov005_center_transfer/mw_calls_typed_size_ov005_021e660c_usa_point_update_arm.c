/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChangeShelfTab ov005_021e660c_usa_point_update
#define StartDisplayFade target_02012198_a5
#define SelectKindTab target_021fce78_a4
#define ShowCaseTurnButton target_02201cac_a3
#define ShowCase target_02201e48_a4
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern void StartDisplayFade(SceneFade *fade, int mode, int frames, int unknown, int wait);
extern void SelectKindTab(CenterScene *scene, int kind, int sound, int locked);
extern void ShowCaseTurnButton(CenterScene *scene, int shown, int now);
extern void ShowCase(CenterScene *scene, int open, int now, int source);
#define kStartShelfTabChange gCenterSteps2[3]  /* 021e66b8 */

/* A tab of an exchange shelf: fades the touch screen out (8 frames) and
 * closes the case; StartShelfTabChange goes on with the other kind. */
void ChangeShelfTab(CenterScene *scene, int tab, int kind)
{
  if (kind != scene->kindTab) {
    scene->kindTab = kind;
    SelectKindTab(scene, kind, 1, 0);
    scene->fade.engines = GRAPHICS_MAIN_ENGINE;
    StartDisplayFade(&scene->fade, SCENE_FADE_OUT, 8, 1, '\x01');
    {
        SceneCallback done;
        done.words[0] = kStartShelfTabChange.words[0];
        done.words[1] = (kStartShelfTabChange.words[1] - SCENE_CALLBACK_ADJUST);
        scene->fade.done = done;
    }
    ShowCase(scene, 0, 0, 0);
    ShowCaseTurnButton(scene, 0, 0);
  }
  return;
}
