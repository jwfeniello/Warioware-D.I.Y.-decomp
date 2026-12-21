#include "wwdiy/title_screen.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern SceneCallback gNoCallback;
void StartDisplayFade(void *, s32, s32, s32, u8);
void SetUpTitleScene(void *);
void ShowTitle(void *);

/* Enters the scene from the start: sets everything up and fades in over
 * 30 frames, with no callback at the end. */
void EnterTitleScene(TitleScreen *title) {
    SetUpTitleScene(title);
    StartDisplayFade(&title->fade, SCENE_FADE_IN, 0x1E, 1, 1U);
    title->fade.done = gNoCallback;
}

/* Enters the scene at the title (probably when coming back to it): sets
 * everything up, shows the title panels and fades in over 16 frames. */
void EnterTitleSceneAtTitle(TitleScreen *title) {
    SetUpTitleScene(title);
    ShowTitle(title);
    StartDisplayFade(&title->fade, SCENE_FADE_IN, 0x10, 1, 1U);
    title->fade.done = gNoCallback;
}
