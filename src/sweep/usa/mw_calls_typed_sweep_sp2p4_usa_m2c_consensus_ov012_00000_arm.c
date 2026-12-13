/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMicrogameMaker ov012_021deca4_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteMicrogameMaker ov012_021df2ac_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructImageBuffer target_01ff81fc
#define DestroyArray target_020b6020
#define DestructTilemap target_02008c44
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestroySoundHandle target_02005b70
#define ReleaseMakerResources target_021e18f4
#define DestructMenuWidget target_0203aa6c
#define DestroySceneObject target_02045da8
#define DestructTextPanel target_02046c20
#define DestroyMemberAt20 target_0200cd04
#define DestructWidget_020129c0 target_020129c0
#define DestructWidgetBase_02012a18 target_02012a18
#define DestructWidget_0203a420 target_0203a420
#define DestructSceneBase target_0203553c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_maker.h"

M2C_UNK ** DestructWidgetList_02012908(M2C_UNK **);
M2C_UNK ** DestructMenuWidget(M2C_UNK **);
M2C_UNK ** DestroySceneObject(M2C_UNK **);
M2C_UNK ** DestructTextPanel(M2C_UNK **);
/* The vtables (see ConstructCreationModeScene). */
extern M2C_UNK target_021ed184;
extern M2C_UNK target_021ed6e0;
extern M2C_UNK target_021ed740;
extern M2C_UNK target_021ed7b0;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
s32 DestructWidget_020129c0(void *);
s32 DestructWidgetBase_02012a18(void *);
s32 DestructWidget_0203a420(void *);
void * DestructImageBuffer(void *);
void * DestructTilemap(void *);
void * DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void ReleaseMakerResources(void *);

/* Frees a widget array and then the list in front of it. */
#define DESTROY_WIDGETS(widgets, list) \
    DestroyArray(scene->widgets, sizeof(scene->widgets) / sizeof(MakerWidget), sizeof(MakerWidget), DestructWidget_02012898); \
    DestructWidgetList_02012908((M2C_UNK **)&scene->list)

/* Destroys the hub scene: restores the vtables, releases the loaded
 * resources (ReleaseMakerResources) and destroys every member in
 * the reverse order of ConstructCreationModeScene, then the scene base. */
void * DestructMicrogameMaker(MicrogameMaker *scene) {
    scene->base.vtable = &target_021ed6e0;
    scene->vtable29EAC = &target_021ed7b0;
    scene->base.control.vtable = &target_021ed740;
    ReleaseMakerResources(scene);
    DestructMenuWidget((M2C_UNK **)&scene->textEditor);
    DestructTextPanel((M2C_UNK **)scene->scriptPanel);
    DestroySoundHandle(scene->fade.sound);
    DestroyMemberAt20(scene->fade.motion);
    DestroySceneObject((M2C_UNK **)scene->sceneText);
    DestructWidget_02012898(&scene->scriptSprite);
    DestructWidget_0203a420(scene->promptSprite);
    DestructWidget_02012898(&scene->commandSprite);
    DESTROY_WIDGETS(longPreview, longPreviewList);
    DESTROY_WIDGETS(shortPreview, shortPreviewList);
    DESTROY_WIDGETS(lengthWidgets, lengthPicker);
    DESTROY_WIDGETS(infoWidgets, infoList);
    DESTROY_WIDGETS(assemblyItems, assemblyList);
    DESTROY_WIDGETS(secondBarMarks, secondBarList);
    DESTROY_WIDGETS(barMarks, barList);
    DESTROY_WIDGETS(songWidgets, songList);
    DESTROY_WIDGETS(musicButtons, musicList);
    DestructWidgetList_02012908((M2C_UNK **)&scene->musicPanel);
    DestroyArray(scene->frameMarks, 16, sizeof(MakerWidget), DestructWidget_02012898);
    DestroyArray(scene->animationPreviews, 4, sizeof(MakerWidget), DestructWidget_02012898);
    DestroyArray(scene->widgetsE784, 4, sizeof(MakerWidget), DestructWidget_02012898);
    DestroyArray(scene->widgetsE1C4, 4, sizeof(MakerWidget), DestructWidget_02012898);
    DestroyArray(scene->animationRows, 4, sizeof(MakerList), DestructWidgetList_02012908);
    DestructWidgetList_02012908((M2C_UNK **)&scene->animationPanel);
    DESTROY_WIDGETS(capacityDigits, capacityList);
    DESTROY_WIDGETS(costDigits, costList);
    DESTROY_WIDGETS(objectNameWidgets, objectNameList);
    DESTROY_WIDGETS(artButtons, artList);
    DestructWidgetList_02012908((M2C_UNK **)&scene->artPanel);
    DestroyArray(&scene->icon, 1, sizeof(MakerWidget), DestructWidget_02012898);
    DestructWidgetList_02012908((M2C_UNK **)&scene->iconList);
    DESTROY_WIDGETS(fadeWidgets, fadeList);
    DESTROY_WIDGETS(importAnimationWidgets, importAnimationList);
    DESTROY_WIDGETS(importWidgets, importList);
    DESTROY_WIDGETS(copyPanelWidgets, copyPanel);
    DESTROY_WIDGETS(objectButtons, objectPanel);
    DESTROY_WIDGETS(partButtons, partPanel);
    DESTROY_WIDGETS(newPartButtons, newPartPanel);
    DESTROY_WIDGETS(gameButtons, gameButtonList);
    DestroyArray(scene->tabButtons, MAKER_TABS, sizeof(MakerButton), DestructWidget_020129c0);
    DestructWidgetBase_02012a18(&scene->tabGroup);
    DestroySoundHandle(scene->drumSound);
    DestroyArray(scene->trackSounds, 4, 8, DestroySoundHandle);
    DestroySoundHandle(scene->sound2864);
    DestroySoundHandle(scene->sound);
    DestroyArray(scene->blinkTilemaps, 2, sizeof(MakerTilemap), DestructTilemap);
    DestructTilemap(&scene->refundTiles);
    DestructTilemap(&scene->spendTiles);
    DestructTilemap(&scene->errorPromptTiles);
    DestructTilemap(&scene->promptTiles);
    DestructTilemap(&scene->tilemap27D0);
    DestroyArray(scene->tabTilemaps, 4, sizeof(MakerTilemap), DestructTilemap);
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
    DestroyArray(scene->animationFrames, 4, sizeof(CanvasSurface), DestructImageBuffer);
    DestructSceneBase(scene, &target_021ed184);
    return scene;
}

/* The deleting destructor: DestructMicrogameMaker, then frees the scene. */
void * DeleteMicrogameMaker(MicrogameMaker *scene) {
    scene->base.vtable = &target_021ed6e0;
    scene->vtable29EAC = &target_021ed7b0;
    scene->base.control.vtable = &target_021ed740;
    ReleaseMakerResources(scene);
    DestructMenuWidget((M2C_UNK **)&scene->textEditor);
    DestructTextPanel((M2C_UNK **)scene->scriptPanel);
    DestroySoundHandle(scene->fade.sound);
    DestroyMemberAt20(scene->fade.motion);
    DestroySceneObject((M2C_UNK **)scene->sceneText);
    DestructWidget_02012898(&scene->scriptSprite);
    DestructWidget_0203a420(scene->promptSprite);
    DestructWidget_02012898(&scene->commandSprite);
    DESTROY_WIDGETS(longPreview, longPreviewList);
    DESTROY_WIDGETS(shortPreview, shortPreviewList);
    DESTROY_WIDGETS(lengthWidgets, lengthPicker);
    DESTROY_WIDGETS(infoWidgets, infoList);
    DESTROY_WIDGETS(assemblyItems, assemblyList);
    DESTROY_WIDGETS(secondBarMarks, secondBarList);
    DESTROY_WIDGETS(barMarks, barList);
    DESTROY_WIDGETS(songWidgets, songList);
    DESTROY_WIDGETS(musicButtons, musicList);
    DestructWidgetList_02012908((M2C_UNK **)&scene->musicPanel);
    DestroyArray(scene->frameMarks, 16, sizeof(MakerWidget), DestructWidget_02012898);
    DestroyArray(scene->animationPreviews, 4, sizeof(MakerWidget), DestructWidget_02012898);
    DestroyArray(scene->widgetsE784, 4, sizeof(MakerWidget), DestructWidget_02012898);
    DestroyArray(scene->widgetsE1C4, 4, sizeof(MakerWidget), DestructWidget_02012898);
    DestroyArray(scene->animationRows, 4, sizeof(MakerList), DestructWidgetList_02012908);
    DestructWidgetList_02012908((M2C_UNK **)&scene->animationPanel);
    DESTROY_WIDGETS(capacityDigits, capacityList);
    DESTROY_WIDGETS(costDigits, costList);
    DESTROY_WIDGETS(objectNameWidgets, objectNameList);
    DESTROY_WIDGETS(artButtons, artList);
    DestructWidgetList_02012908((M2C_UNK **)&scene->artPanel);
    DestroyArray(&scene->icon, 1, sizeof(MakerWidget), DestructWidget_02012898);
    DestructWidgetList_02012908((M2C_UNK **)&scene->iconList);
    DESTROY_WIDGETS(fadeWidgets, fadeList);
    DESTROY_WIDGETS(importAnimationWidgets, importAnimationList);
    DESTROY_WIDGETS(importWidgets, importList);
    DESTROY_WIDGETS(copyPanelWidgets, copyPanel);
    DESTROY_WIDGETS(objectButtons, objectPanel);
    DESTROY_WIDGETS(partButtons, partPanel);
    DESTROY_WIDGETS(newPartButtons, newPartPanel);
    DESTROY_WIDGETS(gameButtons, gameButtonList);
    DestroyArray(scene->tabButtons, MAKER_TABS, sizeof(MakerButton), DestructWidget_020129c0);
    DestructWidgetBase_02012a18(&scene->tabGroup);
    DestroySoundHandle(scene->drumSound);
    DestroyArray(scene->trackSounds, 4, 8, DestroySoundHandle);
    DestroySoundHandle(scene->sound2864);
    DestroySoundHandle(scene->sound);
    DestroyArray(scene->blinkTilemaps, 2, sizeof(MakerTilemap), DestructTilemap);
    DestructTilemap(&scene->refundTiles);
    DestructTilemap(&scene->spendTiles);
    DestructTilemap(&scene->errorPromptTiles);
    DestructTilemap(&scene->promptTiles);
    DestructTilemap(&scene->tilemap27D0);
    DestroyArray(scene->tabTilemaps, 4, sizeof(MakerTilemap), DestructTilemap);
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
    DestroyArray(scene->animationFrames, 4, sizeof(CanvasSurface), DestructImageBuffer);
    DestructSceneBase(scene, &target_021ed184);
    OperatorDelete_02002878(scene);
    return scene;
}
