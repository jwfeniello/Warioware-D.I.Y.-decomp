/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMicrogameMaker ov012_021de4e0_usa_event_array
#define ConstructArrayElements target_020b5f70
#define ConstructSpriteB target_02011758
#define ConstructDisplayContainerB target_0200feb4
#define DestructSprite target_02012898
#define ConstructImageBuffer target_01ff81c4
#define ConstructTilemap target_02008c18
#define ConstructSoundPlayer target_02005b54
#define DestructTilemap target_02008c44
#define DestructImageBuffer target_01ff81fc
#define DestructSoundPlayer target_02005b70
#define ConstructDisplayButton target_02011b58
#define DestructDisplayContainer target_02012908
#define DestructDisplayButton target_020129c0
#define vtable_CGTHome_021ed6e0 target_021ed6e0
#define vtable_CGTHome target_021ed740
#define vtable_CGTHome_021ed7b0 target_021ed7b0
#define ConstructRadioButtonContainer target_02011bc0
#define ConstructDisplayFade target_02011f90
#define ConstructTempoTiming target_020346c0
#define ConstructSceneBase target_02035084
#define ConstructSavingWindow target_02039e10
#define ConstructKeyboard target_0203a888
#define ConstructMask target_02045d24
#define ConstructEventProc target_02046ad8
#define ConstructTask target_0200138c
#define InitTileLayer target_0201683c
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

typedef s32 ArrayElement();
extern ArrayElement ConstructImageBuffer;
extern ArrayElement DestructImageBuffer;
extern ArrayElement ConstructSoundPlayer;
extern ArrayElement DestructSoundPlayer;
extern ArrayElement ConstructTilemap;
extern ArrayElement DestructTilemap;
extern ArrayElement ConstructDisplayContainerB;
extern ArrayElement ConstructSpriteB;
extern ArrayElement ConstructDisplayButton;
extern ArrayElement DestructSprite;
extern ArrayElement DestructDisplayContainer;
extern ArrayElement DestructDisplayButton;
/* The vtables: the scene base's construction table, the scene, its
 * control (0x38) and its virtual base (0x29EAC). */
extern u8 target_021ed184[];
extern u8 vtable_CGTHome_021ed6e0[];
extern u8 vtable_CGTHome[];
extern u8 vtable_CGTHome_021ed7b0[];
extern void * ConstructRadioButtonContainer();
extern void * ConstructDisplayFade();
extern void * ConstructTempoTiming();
extern void * ConstructSceneBase();
extern void * ConstructSavingWindow();
extern void * ConstructKeyboard();
extern void * ConstructMask();
extern void * ConstructEventProc();
extern void ConstructTask();
extern void InitTileLayer();
extern void ConstructArrayElements(void *, unsigned, unsigned, ArrayElement *, ArrayElement *);

/* Builds the hub scene: the scene base, then every member in order (the
 * canvases, tilemaps and sound handles, the tab group and its buttons, each
 * widget list followed by its widget array, the sprites, the fade, the
 * text editor), and clears the scene's own fields. Sets the three vtables
 * (scene, control at 0x38, virtual base at 0x29EAC). */
MicrogameMaker * ConstructMicrogameMaker(MicrogameMaker *scene)
{
  int i;

  ConstructTask(&scene->vtable29EAC);
  ConstructSceneBase(scene, target_021ed184);
  scene->base.vtable = vtable_CGTHome_021ed6e0;
  scene->vtable29EAC = vtable_CGTHome_021ed7b0;
  scene->base.control.vtable = vtable_CGTHome;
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
  ConstructSoundPlayer(scene->sound);
  ConstructSoundPlayer(scene->sound2864);
  ConstructArrayElements(scene->trackSounds, 4, 8, ConstructSoundPlayer, DestructSoundPlayer);
  ConstructSoundPlayer(scene->drumSound);
  ConstructRadioButtonContainer(&scene->tabGroup);
  ConstructArrayElements(scene->tabButtons, MAKER_TABS, sizeof(MakerButton), ConstructDisplayButton, DestructDisplayButton);
  ConstructDisplayContainerB(&scene->gameButtonList);
  ConstructArrayElements(scene->gameButtons, 4, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->newPartPanel);
  ConstructArrayElements(scene->newPartButtons, 2, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->partPanel);
  ConstructArrayElements(scene->partButtons, 2, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->objectPanel);
  ConstructArrayElements(scene->objectButtons, 4, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->copyPanel);
  ConstructArrayElements(scene->copyPanelWidgets, 2, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->importList);
  ConstructArrayElements(scene->importWidgets, 19, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->importAnimationList);
  ConstructArrayElements(scene->importAnimationWidgets, 30, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->fadeList);
  ConstructArrayElements(scene->fadeWidgets, 4, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->iconList);
  ConstructArrayElements(&scene->icon, 1, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->artPanel);
  ConstructDisplayContainerB(&scene->artList);
  ConstructArrayElements(scene->artButtons, ART_BUTTONS, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->objectNameList);
  ConstructArrayElements(scene->objectNameWidgets, 2, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->costList);
  ConstructArrayElements(scene->costDigits, 4, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->capacityList);
  ConstructArrayElements(scene->capacityDigits, 4, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->animationPanel);
  ConstructArrayElements(scene->animationRows, 4, sizeof(MakerList), ConstructDisplayContainerB, DestructDisplayContainer);
  ConstructArrayElements(scene->widgetsE1C4, 4, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructArrayElements(scene->widgetsE784, 4, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructArrayElements(scene->animationPreviews, 4, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructArrayElements(scene->frameMarks, 16, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->musicPanel);
  ConstructDisplayContainerB(&scene->musicList);
  ConstructArrayElements(scene->musicButtons, 6, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->songList);
  ConstructArrayElements(scene->songWidgets, 50, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->barList);
  ConstructArrayElements(scene->barMarks, 9, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->secondBarList);
  ConstructArrayElements(scene->secondBarMarks, 9, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->assemblyList);
  ConstructArrayElements(scene->assemblyItems, 3, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->infoList);
  ConstructArrayElements(scene->infoWidgets, 3, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->lengthPicker);
  ConstructArrayElements(scene->lengthWidgets, 6, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->shortPreviewList);
  ConstructArrayElements(scene->shortPreview, 19, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructDisplayContainerB(&scene->longPreviewList);
  ConstructArrayElements(scene->longPreview, 35, sizeof(MakerWidget), ConstructSpriteB, DestructSprite);
  ConstructSpriteB(&scene->commandSprite);
  ConstructSavingWindow(scene->promptSprite);
  ConstructSpriteB(&scene->scriptSprite);
  ConstructMask(scene->sceneText);
  ConstructDisplayFade(&scene->fade);
  ConstructEventProc(scene->scriptPanel);
  InitTileLayer(&scene->previewLayer);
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
  for (i = 0; i < 4; i++) {
    scene->importAnimations[i] = 1;
  }
  scene->fontFile = 0;
  return scene;
}
