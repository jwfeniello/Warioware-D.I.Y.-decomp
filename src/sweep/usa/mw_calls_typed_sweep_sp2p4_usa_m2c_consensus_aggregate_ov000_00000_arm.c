/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterTitleScene ov000_021de91c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define EnterTitleSceneAtTitle ov000_021e0860_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define ShowControlWithParams target_02012198
#define SetUpTitleScene target_021e08b8
#define ShowTitle target_021e1a88
/* NAMES END */
#include "wwdiy/title_screen.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern SceneCallback gNoCallback;
void ShowControlWithParams(void *, s32, s32, s32, u8);
void SetUpTitleScene(void *);
void ShowTitle(void *);

/* Enters the scene from the start: sets everything up and fades in over
 * 30 frames, with no callback at the end. */
void EnterTitleScene(TitleScreen *title) {
    SetUpTitleScene(title);
    ShowControlWithParams(&title->fade, SCENE_FADE_IN, 0x1E, 1, 1U);
    title->fade.done = gNoCallback;
}

/* Enters the scene at the title (probably when coming back to it): sets
 * everything up, shows the title panels and fades in over 16 frames. */
void EnterTitleSceneAtTitle(TitleScreen *title) {
    SetUpTitleScene(title);
    ShowTitle(title);
    ShowControlWithParams(&title->fade, SCENE_FADE_IN, 0x10, 1, 1U);
    title->fade.done = gNoCallback;
}
