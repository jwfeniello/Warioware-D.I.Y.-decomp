/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMicrogameMaker ov012_021de4e0_usa_event_array
#define ConstructArrayElements target_020b5f70
#define ConstructWidgetList_02011758 target_02011758
#define ConstructMenuControlBaseB target_0200feb4
#define DestructWidget_02012898 target_02012898
#define ConstructImageBuffer target_01ff81c4
#define ConstructTilemap target_02008c18
#define InitSoundHandle target_02005b54
#define DestructTilemap target_02008c44
#define DestructImageBuffer target_01ff81fc
#define DestroySoundHandle target_02005b70
#define ConstructDerivedObject target_02011b58
#define DestructWidgetList_02012908 target_02012908
#define DestructWidget_020129c0 target_020129c0
#define InitCallbackWidget target_02011bc0
#define ConstructListControl target_02011f90
#define ConstructTempoTiming target_020346c0
#define ConstructSceneBase target_02035084
#define ConstructPromptSprite target_02039e10
#define ConstructKeyboard target_0203a888
#define ConstructMask target_02045d24
#define ConstructEventProc target_02046ad8
#define ConstructResourceHandle target_0200138c
#define InitWidgetArray target_0201683c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_maker.h"

typedef M2C_UNK ArrayElement();
extern ArrayElement ConstructImageBuffer;
extern ArrayElement DestructImageBuffer;
extern ArrayElement InitSoundHandle;
extern ArrayElement DestroySoundHandle;
extern ArrayElement ConstructTilemap;
extern ArrayElement DestructTilemap;
extern ArrayElement ConstructMenuControlBaseB;
extern ArrayElement ConstructWidgetList_02011758;
extern ArrayElement ConstructDerivedObject;
extern ArrayElement DestructWidget_02012898;
extern ArrayElement DestructWidgetList_02012908;
extern ArrayElement DestructWidget_020129c0;
/* The vtables: the scene base's construction table, the scene, its
 * control (0x38) and its virtual base (0x29EAC). */
extern u8 target_021ed184[];
extern u8 target_021ed6e0[];
extern u8 target_021ed740[];
extern u8 target_021ed7b0[];
extern void * InitCallbackWidget();
extern void * ConstructListControl();
extern void * ConstructTempoTiming();
extern void * ConstructSceneBase();
extern void * ConstructPromptSprite();
extern void * ConstructKeyboard();
extern void * ConstructMask();
extern void * ConstructEventProc();
extern void ConstructResourceHandle();
extern void InitWidgetArray();
extern void ConstructArrayElements(void *, unsigned, unsigned, ArrayElement *, ArrayElement *);

/* Builds the hub scene: the scene base, then every member in order (the
 * canvases, tilemaps and sound handles, the tab group and its buttons, each
 * widget list followed by its widget array, the sprites, the fade, the
 * text editor), and clears the scene's own fields. Sets the three vtables
 * (scene, control at 0x38, virtual base at 0x29EAC). */
MicrogameMaker * ConstructMicrogameMaker(MicrogameMaker *scene)
{
  int i;

  ConstructResourceHandle(&scene->vtable29EAC);
  ConstructSceneBase(scene, target_021ed184);
  scene->base.vtable = target_021ed6e0;
  scene->vtable29EAC = target_021ed7b0;
  scene->base.control.vtable = target_021ed740;
  ConstructArrayElements(scene->animationFrames, 4, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
  ConstructImageBuffer(&scene->promptImage);
  ConstructImageBuffer(&scene->backgroundPicture);
  ConstructImageBuffer(&scene->scenePicture);
  ConstructImageBuffer(&scene->smallBackgroundPicture);
  ConstructImageBuffer(&scene->smallScenePicture);
  ConstructImageBuffer(&scene->image2640);
  ConstructImageBuffer(&scene->commandImage);
  ConstructImageBuffer(&scene->overviewBlank1);
  ConstructImageBuffer(&scene->overviewBlank2);
  ConstructImageBuffer(&scene->overview1);
  ConstructImageBuffer(&scene->overview2);
  ConstructTilemap(&scene->frameTiles);
  ConstructTilemap(&scene->panelTilemap);
  ConstructTilemap(&scene->tilemap2758);
  ConstructTilemap(&scene->tilemap276C);
  ConstructArrayElements(scene->tabTilemaps, 4, sizeof(MakerTilemap), ConstructTilemap, DestructTilemap);
  ConstructTilemap(&scene->tilemap27D0);
  ConstructTilemap(&scene->promptTiles);
  ConstructTilemap(&scene->errorPromptTiles);
  ConstructTilemap(&scene->spendTiles);
  ConstructTilemap(&scene->refundTiles);
  ConstructArrayElements(scene->blinkTilemaps, 2, sizeof(MakerTilemap), ConstructTilemap, DestructTilemap);
  InitSoundHandle(scene->sound);
  InitSoundHandle(scene->sound2864);
  ConstructArrayElements(scene->trackSounds, 4, 8, InitSoundHandle, DestroySoundHandle);
  InitSoundHandle(scene->drumSound);
  InitCallbackWidget(&scene->tabGroup);
  ConstructArrayElements(scene->tabButtons, MAKER_TABS, sizeof(MakerButton), ConstructDerivedObject, DestructWidget_020129c0);
  ConstructMenuControlBaseB(&scene->gameButtonList);
  ConstructArrayElements(scene->gameButtons, 4, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->newPartPanel);
  ConstructArrayElements(scene->newPartButtons, 2, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->partPanel);
  ConstructArrayElements(scene->partButtons, 2, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->objectPanel);
  ConstructArrayElements(scene->objectButtons, 4, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->copyPanel);
  ConstructArrayElements(scene->copyPanelWidgets, 2, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->importList);
  ConstructArrayElements(scene->importWidgets, 19, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->importAnimationList);
  ConstructArrayElements(scene->importAnimationWidgets, 30, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->fadeList);
  ConstructArrayElements(scene->fadeWidgets, 4, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->iconList);
  ConstructArrayElements(&scene->icon, 1, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->artPanel);
  ConstructMenuControlBaseB(&scene->artList);
  ConstructArrayElements(scene->artButtons, ART_BUTTONS, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->objectNameList);
  ConstructArrayElements(scene->objectNameWidgets, 2, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->costList);
  ConstructArrayElements(scene->costDigits, 4, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->capacityList);
  ConstructArrayElements(scene->capacityDigits, 4, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->animationPanel);
  ConstructArrayElements(scene->animationRows, 4, sizeof(MakerList), ConstructMenuControlBaseB, DestructWidgetList_02012908);
  ConstructArrayElements(scene->widgetsE1C4, 4, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructArrayElements(scene->widgetsE784, 4, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructArrayElements(scene->animationPreviews, 4, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructArrayElements(scene->frameMarks, 16, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->musicPanel);
  ConstructMenuControlBaseB(&scene->musicList);
  ConstructArrayElements(scene->musicButtons, 6, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->songList);
  ConstructArrayElements(scene->songWidgets, 50, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->barList);
  ConstructArrayElements(scene->barMarks, 9, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->secondBarList);
  ConstructArrayElements(scene->secondBarMarks, 9, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->assemblyList);
  ConstructArrayElements(scene->assemblyItems, 3, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->infoList);
  ConstructArrayElements(scene->infoWidgets, 3, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->lengthPicker);
  ConstructArrayElements(scene->lengthWidgets, 6, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->shortPreviewList);
  ConstructArrayElements(scene->shortPreview, 19, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(&scene->longPreviewList);
  ConstructArrayElements(scene->longPreview, 35, sizeof(MakerWidget), ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructWidgetList_02011758(&scene->commandSprite);
  ConstructPromptSprite(scene->promptSprite);
  ConstructWidgetList_02011758(&scene->scriptSprite);
  ConstructMask(scene->sceneText);
  ConstructListControl(&scene->fade);
  ConstructEventProc(scene->scriptPanel);
  InitWidgetArray(&scene->previewLayer);
  ConstructTempoTiming(&scene->songTiming);
  ConstructKeyboard(&scene->textEditor);
  i = 0;
  scene->paletteFile = 0;
  scene->textureFile = 0;
  scene->spritePalette = 0;
  scene->spriteCharacters = 0;
  scene->previousArtItem = 0;
  scene->copySourceItem = MAKER_NO_ITEM;
  scene->copyCost = 1;
  for (; i != 4; ++i) {
    scene->previewFrame[i] = 0;
  }
  scene->copyRules = 0;
  scene->songState = SONG_STOPPED;
  scene->songPass = 0;
  scene->lengthChoice = 0;
  i = 0;
  do {
    scene->importAnimations[i] = 1;
    ++i;
  } while (i < 4);
  scene->fontFile = 0;
  return scene;
}
