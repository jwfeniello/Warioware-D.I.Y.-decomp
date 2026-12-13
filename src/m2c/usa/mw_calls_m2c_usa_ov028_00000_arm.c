/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressComicBackButton ov028_021df354_usa_m2c
#define CallReleaseSceneBuffers ov028_021de97c_usa_m2c
#define EndComicPlayer ov028_021df500_usa_m2c
#define ReturnToPreviousScene target_020022b0
#define ActivateButtonAndPlaySound target_02037bd4
#define ReleaseComicPlayerResources target_021df180
#define LeaveComicPlayer target_021df420
/* NAMES END */
#include "wwdiy/comic_player.h"

/* Declared without prototypes, as the generated source had them. */
 ReturnToPreviousScene();
 ActivateButtonAndPlaySound();
 ReleaseComicPlayerResources();
 LeaveComicPlayer();

/* COMIC_STEP_PRESS_BACK, the back button's press handler: leaves the
 * player. */
void PressComicBackButton(ComicPlayer *scene, MenuSprite *button) {
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    LeaveComicPlayer(scene, button);
}

/* A scene virtual function: releases the scene's buffers. */
void CallReleaseSceneBuffers(void) {
    ReleaseComicPlayerResources();
}

/* COMIC_STEP_END, after the leaving fade: ends the scene (ReturnToPreviousScene
 * on the scene manager). */
void EndComicPlayer(ComicPlayer *scene) {
    ReturnToPreviousScene(scene->base.manager);
}
