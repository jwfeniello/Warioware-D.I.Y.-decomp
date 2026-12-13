/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EndFactoryScene ov006_021e0db4_usa_m2c
#define CallReleaseFactoryResources ov006_021deb2c_usa_m2c
#define PressFactoryBackButton ov006_021df690_usa_m2c
#define CloseFactoryPrompt ov006_021e0ab4_usa_m2c
#define PressSoundOption ov006_021dff00_usa_m2c
#define PressFactoryMenuItem ov006_021df664_usa_m2c
#define SetSpriteFieldA4Zero ov006_021e0dc4_usa_m2c
#define ActivateButtonAndPlaySound target_02037bd4
#define ReturnToPreviousScene target_020022b0
#define SetSpriteFieldA4 target_020022bc
#define CancelPromptWindow target_020387d4
#define ReleaseFactoryResources target_021df3d4
#define LeaveFactoryScene target_021e0d4c
#define SelectFactoryMenuItem target_021e0e64
#define SelectSoundMode target_021e0f88
/* NAMES END */
#include "wwdiy/factory_settings.h"

/* Declared without prototypes, as the generated source had them. */
 ReturnToPreviousScene();
 SetSpriteFieldA4();
 ActivateButtonAndPlaySound();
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
    ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
    LeaveFactoryScene(scene, 0);
}

/* FACTORY_STEP_CLOSE_PROMPT: closes the prompt window. */
void CloseFactoryPrompt(void) {
    CancelPromptWindow();
}

/* Press handler of a sound mode (FACTORY_STEP_PRESS_SOUND): selects the
 * mode with the sprite's id. */
void PressSoundOption(FactoryScene *scene, FactorySprite *option) {
    ActivateButtonAndPlaySound(scene, option, 0, 1, 0);
    SelectSoundMode(scene, (int) option->id);
}

/* Press handler of a menu item (FACTORY_STEP_PRESS_MENU_ITEM): selects the
 * item with the sprite's id. */
void PressFactoryMenuItem(FactoryScene *scene, FactorySprite *item) {
    ActivateButtonAndPlaySound(scene, item, 0, 1, 0);
    SelectFactoryMenuItem(scene, (int) item->id);
}

/* FACTORY_STEP_RESTART, after the erase: SetSpriteFieldA4(manager, 0),
 * probably restarting the game from its first scene. */
void SetSpriteFieldA4Zero(FactoryScene *scene) {
    SetSpriteFieldA4(scene->base.manager, 0);
}
