#include "wwdiy/comic_player.h"

/* Declared without prototypes, as the generated source had them. */
 ReturnToPreviousScene();
 ShowButtonStateAndPlaySound();
 ReleaseComicPlayerResources();
 LeaveComicPlayer();

/* COMIC_STEP_PRESS_BACK, the back button's press handler: leaves the
 * player. */
void PressComicBackButton(ComicPlayer *scene, MenuSprite *button) {
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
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
