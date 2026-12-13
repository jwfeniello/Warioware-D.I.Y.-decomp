/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreMakerPanels ov012_021e3f2c_usa_refined
#define SetControlVisibility target_0200ea20
#define DrawCreationModeBackgrounds target_021e787c
#define RefreshMakerPartButtons target_021e7c8c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern s32 gMakerArtItem;
void SetControlVisibility(void *, s32);
void DrawCreationModeBackgrounds(void *);
void RefreshMakerPartButtons(void *);

/* Shows the hub again after the keyboard: unlocks input, hides the
 * keyboard, redraws the backgrounds, shows the tabs and the art list,
 * the capacity list for an object, the panel of the tab shown (the art
 * panel, the music panel, the assembly list with the command sprite, or
 * the info list), shows and unlocks gameButtonList, hides the length picker
 * and redraws the status. The scene is accessed as volatile: every read of
 * the tab is a load of its own in the retail code. */
void RestoreMakerPanels(volatile MicrogameMaker *scene) {
    s32 isObject;
    s32 onArt;
    s32 onMusic;
    s32 onAssembly;
    s32 onAssembly2;
    s32 onInfo;

    scene->base.control.flags &= ~MAKER_LOCKED;
    SetControlVisibility((void *) &scene->textEditor, 0);
    DrawCreationModeBackgrounds((void *) scene);
    SetControlVisibility((void *) &scene->tabGroup, 1);
    SetControlVisibility((void *) &scene->artList, 1);
    if (gMakerArtItem != MAKER_ART_BACKGROUND) {
        isObject = 1;
    } else {
        isObject = 0;
    }
    scene->capacityList.flags2C = (scene->capacityList.flags2C & ~MAKER_ACTIVE) | (isObject & 1);
    if (scene->tabGroup.selected == MAKER_TAB_ART) {
        onArt = 1;
    } else {
        onArt = 0;
    }
    SetControlVisibility((void *) &scene->artPanel, onArt);
    if (scene->tabGroup.selected == MAKER_TAB_MUSIC) {
        onMusic = 1;
    } else {
        onMusic = 0;
    }
    SetControlVisibility((void *) &scene->musicPanel, onMusic);
    if (scene->tabGroup.selected == MAKER_TAB_ASSEMBLY) {
        onAssembly = 1;
    } else {
        onAssembly = 0;
    }
    SetControlVisibility((void *) &scene->assemblyList, onAssembly);
    if (scene->tabGroup.selected == MAKER_TAB_ASSEMBLY) {
        onAssembly2 = 1;
    } else {
        onAssembly2 = 0;
    }
    SetControlVisibility((void *) &scene->commandSprite, onAssembly2);
    if (scene->tabGroup.selected == MAKER_TAB_INFO) {
        onInfo = 1;
    } else {
        onInfo = 0;
    }
    SetControlVisibility((void *) &scene->infoList, onInfo);
    SetControlVisibility((void *) &scene->gameButtonList, 1);
    SetControlVisibility((void *) &scene->lengthPicker, 0);
    scene->gameButtonList.flags &= ~MAKER_LOCKED;
    RefreshMakerPartButtons((void *) scene);
}
