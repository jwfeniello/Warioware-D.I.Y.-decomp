/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneFadeAndResetPos_021de8dc ov028_021de8dc_usa_m2c_consensus_sweep_sp2p4_aggregate
#define InitSceneFadeAndResetPos_021de988 ov028_021de988_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define ShowControlWithParams target_02012198
#define CallInitializeScenePromptControls target_0203566c
#define InitComicPlayerDisplay target_021de9d8
/* NAMES END */
#include "wwdiy/comic_player.h"

extern SceneCallback gNoCallback;
void ShowControlWithParams(void *, int, int, int, unsigned char);
void CallInitializeScenePromptControls(void);
void InitComicPlayerDisplay(ComicPlayer *);   /* func_ov028_021de9d8, the display setup */

/* A scene virtual function: sets up the prompt controls and the display,
 * then fades in. CallInitializeScenePromptControls gets the scene in r0
 * from the entry, as the retail code does. */
void InitSceneFadeAndResetPos_021de8dc(ComicPlayer *scene) {
    CallInitializeScenePromptControls();
    InitComicPlayerDisplay(scene);
    ShowControlWithParams(&scene->fade, COMIC_FADE_IN, COMIC_FADE_COLOR, 1, 1U);
    scene->fade.done = gNoCallback;
}

/* A scene virtual function: sets up the display and fades in. */
void InitSceneFadeAndResetPos_021de988(ComicPlayer *scene) {
    InitComicPlayerDisplay(scene);
    ShowControlWithParams(&scene->fade, COMIC_FADE_IN, COMIC_FADE_COLOR, 1, 1U);
    scene->fade.done = gNoCallback;
}
