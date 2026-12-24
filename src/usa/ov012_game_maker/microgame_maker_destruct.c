typedef unsigned int u32;
typedef unsigned int u32;
typedef int s32;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/decls/itcm.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_lib_c_runtime.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov012_game_maker.h"

/* The vtables (see ConstructMicrogameMaker). */
extern s32 target_021ed184;
void ReleaseMakerResources(void *);

/* Frees a widget array and then the list in front of it. */
#define DESTROY_WIDGETS(widgets, list) \
    __cxa_vec_cleanup(scene->widgets, sizeof(scene->widgets) / sizeof(MakerWidget), sizeof(MakerWidget), DestructSprite); \
    DestructDisplayContainer((s32 **)&scene->list)

/* Destroys the hub scene: restores the vtables, releases the loaded
 * resources (ReleaseMakerResources) and destroys every member in
 * the reverse order of ConstructMicrogameMaker, then the scene base. */
void * DestructMicrogameMaker(MicrogameMaker *scene) {
    scene->base.vtable = &vtable_CGTHome_021ed6e0;
    scene->vtable29EAC = &vtable_CGTHome_021ed7b0;
    scene->base.control.vtable = &vtable_CGTHome;
    ReleaseMakerResources(scene);
    DestructKeyboard((s32 **)&scene->textEditor);
    DestructEventProc((s32 **)&scene->scriptPanel);
    DestructSoundPlayer(scene->fade.sound);
    DestructMotion(scene->fade.motion);
    DestructMask((s32 **)&scene->sceneText);
    DestructSprite(&scene->scriptSprite);
    DestructSavingWindow(&scene->promptSprite);
    DestructSprite(&scene->commandSprite);
    DESTROY_WIDGETS(longPreview, longPreviewList);
    DESTROY_WIDGETS(shortPreview, shortPreviewList);
    DESTROY_WIDGETS(lengthWidgets, lengthPicker);
    DESTROY_WIDGETS(infoWidgets, infoList);
    DESTROY_WIDGETS(assemblyItems, assemblyList);
    DESTROY_WIDGETS(secondBarMarks, secondBarList);
    DESTROY_WIDGETS(barMarks, barList);
    DESTROY_WIDGETS(songWidgets, songList);
    DESTROY_WIDGETS(musicButtons, musicList);
    DestructDisplayContainer((s32 **)&scene->musicPanel);
    __cxa_vec_cleanup(scene->frameMarks, 16, sizeof(MakerWidget), DestructSprite);
    __cxa_vec_cleanup(scene->animationPreviews, 4, sizeof(MakerWidget), DestructSprite);
    __cxa_vec_cleanup(scene->widgetsE784, 4, sizeof(MakerWidget), DestructSprite);
    __cxa_vec_cleanup(scene->widgetsE1C4, 4, sizeof(MakerWidget), DestructSprite);
    __cxa_vec_cleanup(scene->animationRows, 4, sizeof(MakerList), DestructDisplayContainer);
    DestructDisplayContainer((s32 **)&scene->animationPanel);
    DESTROY_WIDGETS(capacityDigits, capacityList);
    DESTROY_WIDGETS(costDigits, costList);
    DESTROY_WIDGETS(objectNameWidgets, objectNameList);
    DESTROY_WIDGETS(artButtons, artList);
    DestructDisplayContainer((s32 **)&scene->artPanel);
    __cxa_vec_cleanup(&scene->icon, 1, sizeof(MakerWidget), DestructSprite);
    DestructDisplayContainer((s32 **)&scene->iconList);
    DESTROY_WIDGETS(fadeWidgets, fadeList);
    DESTROY_WIDGETS(importAnimationWidgets, importAnimationList);
    DESTROY_WIDGETS(importWidgets, importList);
    DESTROY_WIDGETS(copyPanelWidgets, copyPanel);
    DESTROY_WIDGETS(objectButtons, objectPanel);
    DESTROY_WIDGETS(partButtons, partPanel);
    DESTROY_WIDGETS(newPartButtons, newPartPanel);
    DESTROY_WIDGETS(gameButtons, gameButtonList);
    __cxa_vec_cleanup(scene->tabButtons, MAKER_TABS, sizeof(MakerButton), DestructDisplayButton);
    DestructRadioButtonContainer(&scene->tabGroup);
    DestructSoundPlayer(scene->drumSound);
    __cxa_vec_cleanup(scene->trackSounds, 4, 8, DestructSoundPlayer);
    DestructSoundPlayer(scene->sound2864);
    DestructSoundPlayer(scene->sound);
    __cxa_vec_cleanup(scene->blinkTilemaps, 2, sizeof(MakerTilemap), DestructTilemap);
    DestructTilemap(&scene->refundTiles);
    DestructTilemap(&scene->spendTiles);
    DestructTilemap(&scene->errorPromptTiles);
    DestructTilemap(&scene->promptTiles);
    DestructTilemap(&scene->tilemap27D0);
    __cxa_vec_cleanup(scene->tabTilemaps, 4, sizeof(MakerTilemap), DestructTilemap);
    DestructTilemap(&scene->tilemap276C);
    DestructTilemap(&scene->tilemap2758);
    DestructTilemap(&scene->panelTilemap);
    DestructTilemap(&scene->frameTiles);
    DestructImageBuffer(&scene->overview2);
    DestructImageBuffer(&scene->overview1);
    DestructImageBuffer(&scene->overviewBlank2);
    DestructImageBuffer(&scene->overviewBlank1);
    DestructImageBuffer(&scene->commandImage);
    DestructImageBuffer(&scene->image2640);
    DestructImageBuffer(&scene->smallScenePicture);
    DestructImageBuffer(&scene->smallBackgroundPicture);
    DestructImageBuffer(&scene->scenePicture);
    DestructImageBuffer(&scene->backgroundPicture);
    DestructImageBuffer(&scene->promptImage);
    __cxa_vec_cleanup(scene->animationFrames, 4, sizeof(CanvasSurface), DestructImageBuffer);
    DestructSceneBase(scene, &target_021ed184);
    return scene;
}

/* The deleting destructor: DestructMicrogameMaker, then frees the scene. */
void * DeleteMicrogameMaker(MicrogameMaker *scene) {
    scene->base.vtable = &vtable_CGTHome_021ed6e0;
    scene->vtable29EAC = &vtable_CGTHome_021ed7b0;
    scene->base.control.vtable = &vtable_CGTHome;
    ReleaseMakerResources(scene);
    DestructKeyboard((s32 **)&scene->textEditor);
    DestructEventProc((s32 **)&scene->scriptPanel);
    DestructSoundPlayer(scene->fade.sound);
    DestructMotion(scene->fade.motion);
    DestructMask((s32 **)&scene->sceneText);
    DestructSprite(&scene->scriptSprite);
    DestructSavingWindow(&scene->promptSprite);
    DestructSprite(&scene->commandSprite);
    DESTROY_WIDGETS(longPreview, longPreviewList);
    DESTROY_WIDGETS(shortPreview, shortPreviewList);
    DESTROY_WIDGETS(lengthWidgets, lengthPicker);
    DESTROY_WIDGETS(infoWidgets, infoList);
    DESTROY_WIDGETS(assemblyItems, assemblyList);
    DESTROY_WIDGETS(secondBarMarks, secondBarList);
    DESTROY_WIDGETS(barMarks, barList);
    DESTROY_WIDGETS(songWidgets, songList);
    DESTROY_WIDGETS(musicButtons, musicList);
    DestructDisplayContainer((s32 **)&scene->musicPanel);
    __cxa_vec_cleanup(scene->frameMarks, 16, sizeof(MakerWidget), DestructSprite);
    __cxa_vec_cleanup(scene->animationPreviews, 4, sizeof(MakerWidget), DestructSprite);
    __cxa_vec_cleanup(scene->widgetsE784, 4, sizeof(MakerWidget), DestructSprite);
    __cxa_vec_cleanup(scene->widgetsE1C4, 4, sizeof(MakerWidget), DestructSprite);
    __cxa_vec_cleanup(scene->animationRows, 4, sizeof(MakerList), DestructDisplayContainer);
    DestructDisplayContainer((s32 **)&scene->animationPanel);
    DESTROY_WIDGETS(capacityDigits, capacityList);
    DESTROY_WIDGETS(costDigits, costList);
    DESTROY_WIDGETS(objectNameWidgets, objectNameList);
    DESTROY_WIDGETS(artButtons, artList);
    DestructDisplayContainer((s32 **)&scene->artPanel);
    __cxa_vec_cleanup(&scene->icon, 1, sizeof(MakerWidget), DestructSprite);
    DestructDisplayContainer((s32 **)&scene->iconList);
    DESTROY_WIDGETS(fadeWidgets, fadeList);
    DESTROY_WIDGETS(importAnimationWidgets, importAnimationList);
    DESTROY_WIDGETS(importWidgets, importList);
    DESTROY_WIDGETS(copyPanelWidgets, copyPanel);
    DESTROY_WIDGETS(objectButtons, objectPanel);
    DESTROY_WIDGETS(partButtons, partPanel);
    DESTROY_WIDGETS(newPartButtons, newPartPanel);
    DESTROY_WIDGETS(gameButtons, gameButtonList);
    __cxa_vec_cleanup(scene->tabButtons, MAKER_TABS, sizeof(MakerButton), DestructDisplayButton);
    DestructRadioButtonContainer(&scene->tabGroup);
    DestructSoundPlayer(scene->drumSound);
    __cxa_vec_cleanup(scene->trackSounds, 4, 8, DestructSoundPlayer);
    DestructSoundPlayer(scene->sound2864);
    DestructSoundPlayer(scene->sound);
    __cxa_vec_cleanup(scene->blinkTilemaps, 2, sizeof(MakerTilemap), DestructTilemap);
    DestructTilemap(&scene->refundTiles);
    DestructTilemap(&scene->spendTiles);
    DestructTilemap(&scene->errorPromptTiles);
    DestructTilemap(&scene->promptTiles);
    DestructTilemap(&scene->tilemap27D0);
    __cxa_vec_cleanup(scene->tabTilemaps, 4, sizeof(MakerTilemap), DestructTilemap);
    DestructTilemap(&scene->tilemap276C);
    DestructTilemap(&scene->tilemap2758);
    DestructTilemap(&scene->panelTilemap);
    DestructTilemap(&scene->frameTiles);
    DestructImageBuffer(&scene->overview2);
    DestructImageBuffer(&scene->overview1);
    DestructImageBuffer(&scene->overviewBlank2);
    DestructImageBuffer(&scene->overviewBlank1);
    DestructImageBuffer(&scene->commandImage);
    DestructImageBuffer(&scene->image2640);
    DestructImageBuffer(&scene->smallScenePicture);
    DestructImageBuffer(&scene->smallBackgroundPicture);
    DestructImageBuffer(&scene->scenePicture);
    DestructImageBuffer(&scene->backgroundPicture);
    DestructImageBuffer(&scene->promptImage);
    __cxa_vec_cleanup(scene->animationFrames, 4, sizeof(CanvasSurface), DestructImageBuffer);
    DestructSceneBase(scene, &target_021ed184);
    OperatorDelete_02002878(scene);
    return scene;
}
