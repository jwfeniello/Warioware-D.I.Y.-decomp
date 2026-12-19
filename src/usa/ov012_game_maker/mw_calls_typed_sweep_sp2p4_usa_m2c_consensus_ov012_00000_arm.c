/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMicrogameMaker ov012_021deca4_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteMicrogameMaker ov012_021df2ac_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructImageBuffer target_01ff81fc
#define __cxa_vec_cleanup target_020b6020
#define DestructTilemap target_02008c44
#define DestructSprite target_02012898
#define DestructDisplayContainer target_02012908
#define DestructSoundPlayer target_02005b70
#define ReleaseMakerResources target_021e18f4
#define DestructKeyboard target_0203aa6c
#define DestructMask target_02045da8
#define DestructEventProc target_02046c20
#define vtable_CGTHome_021ed6e0 target_021ed6e0
#define vtable_CGTHome target_021ed740
#define vtable_CGTHome_021ed7b0 target_021ed7b0
#define DestructMotion target_0200cd04
#define DestructDisplayButton target_020129c0
#define DestructRadioButtonContainer target_02012a18
#define DestructSavingWindow target_0203a420
#define DestructSceneBase target_0203553c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef unsigned int u32;
typedef int s32;
#include "wwdiy/microgame_maker.h"

s32 ** DestructDisplayContainer(s32 **);
s32 ** DestructKeyboard(s32 **);
s32 ** DestructMask(s32 **);
s32 ** DestructEventProc(s32 **);
/* The vtables (see ConstructMicrogameMaker). */
extern s32 target_021ed184;
extern s32 vtable_CGTHome_021ed6e0;
extern s32 vtable_CGTHome;
extern s32 vtable_CGTHome_021ed7b0;
s32 DestructSoundPlayer(void *);
s32 DestructMotion(void *);
s32 DestructSprite(void *);
s32 DestructDisplayButton(void *);
s32 DestructRadioButtonContainer(void *);
s32 DestructSavingWindow(void *);
void * DestructImageBuffer(void *);
void * DestructTilemap(void *);
void * DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void __cxa_vec_cleanup(void *, s32, s32, void *);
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
    DestructEventProc((s32 **)scene->scriptPanel);
    DestructSoundPlayer(scene->fade.sound);
    DestructMotion(scene->fade.motion);
    DestructMask((s32 **)scene->sceneText);
    DestructSprite(&scene->scriptSprite);
    DestructSavingWindow(scene->promptSprite);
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
    DestructEventProc((s32 **)scene->scriptPanel);
    DestructSoundPlayer(scene->fade.sound);
    DestructMotion(scene->fade.motion);
    DestructMask((s32 **)scene->sceneText);
    DestructSprite(&scene->scriptSprite);
    DestructSavingWindow(scene->promptSprite);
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
