#include "wwdiy/factory_settings.h"

/* Declared without prototypes, as the generated source had them. */
 ReturnToPreviousScene();
 ResetSceneStack();
 ShowButtonStateAndPlaySound();
 CancelPromptWindow();
 ReleaseFactoryResources();
 LeaveFactoryScene();
 SelectFactoryMenuItem();
 SelectSoundMode();

/* FACTORY_STEP_END, after the leaving fade: ends the scene
 * (ReturnToPreviousScene on the scene manager). */
void EndFactoryScene(FactoryScene *scene) {
    ReturnToPreviousScene(scene->base.manager);
}

/* A scene virtual function: releases the scene's resources. */
void CallReleaseFactoryResources(void) {
    ReleaseFactoryResources();
}

/* Press handler of the menu's back button (FACTORY_STEP_PRESS_BACK). */
void PressFactoryBackButton(FactoryScene *scene, FactorySprite *button) {
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
    LeaveFactoryScene(scene, 0);
}

/* FACTORY_STEP_CLOSE_PROMPT: closes the prompt window. */
void CloseFactoryPrompt(void) {
    CancelPromptWindow();
}

/* Press handler of a sound mode (FACTORY_STEP_PRESS_SOUND): selects the
 * mode with the sprite's id. */
void PressSoundOption(FactoryScene *scene, FactorySprite *option) {
    ShowButtonStateAndPlaySound(scene, option, 0, 1, 0);
    SelectSoundMode(scene, (int) option->id);
}

/* Press handler of a menu item (FACTORY_STEP_PRESS_MENU_ITEM): selects the
 * item with the sprite's id. */
void PressFactoryMenuItem(FactoryScene *scene, FactorySprite *item) {
    ShowButtonStateAndPlaySound(scene, item, 0, 1, 0);
    SelectFactoryMenuItem(scene, (int) item->id);
}

/* FACTORY_STEP_RESTART, after the erase: ResetSceneStack(manager, 0),
 * probably restarting the game from its first scene. */
void SetSpriteFieldA4Zero(FactoryScene *scene) {
    ResetSceneStack(scene->base.manager, 0);
}
