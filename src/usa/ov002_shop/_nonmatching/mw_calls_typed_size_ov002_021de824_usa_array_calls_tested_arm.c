/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructShopScene ov002_021de824_usa_array_calls
#define ConstructArrayElements target_020b5f70_a5
#define ConstructTilemap target_02008c18_a1
#define ConstructImageBuffer target_01ff81c4_a1
#define ConstructDisplayObjectB target_0200dcd0_a1
#define ConstructSoundPlayer target_02005b54_a1
#define ConstructSpriteB target_02011758_a1
#define DestructImageBuffer target_01ff81fc
#define DestructTilemap target_02008c44
#define DestructSoundPlayer target_02005b70
#define DestructSprite target_02012898
#define ConstructPalette target_02007930_a1
#define ConstructTask target_0200138c_a1
#define ConstructSceneBase target_02035084_a2
#define ConstructDisplayContainerB target_0200feb4_a1
#define ConstructCaseBase target_02040814_a1
#define ConstructStagePlate target_021dee1c_a1
#define ConstructShelf target_0203d560_a1
#define ConstructSavingWindow target_02039e10_a1
#define ConstructMask target_02045d24_a1
#define ConstructDisplayFade target_02011f90_a1
#define ConstructEventProc target_02046ad8_a1
#define ConstructKeyboard target_0203a888_a1
#define ConstructTempoTiming target_020346c0_a1
#define vtable_CShop_021f0420 target_021f0420
#define vtable_CShop target_021f0480
#define vtable_CShop_021f04f0 target_021f04f0
/* NAMES END */
#include "wwdiy/shop.h"
typedef unsigned char u8;

/* Constructors and destructors ConstructArrayElements runs on each element.
 * target_01ff81c4, target_02008c18, ConstructSoundPlayer and ConstructSpriteB
 * are ConstructImageBuffer, ConstructTilemap, target_02005b54 and
 * target_02011758 again, under the link names of their other prototypes. */
typedef void ElementFunction(void *);
extern ElementFunction target_01ff81c4, DestructImageBuffer;
extern ElementFunction target_02008c18, DestructTilemap;
extern ElementFunction target_02005b54, DestructSoundPlayer;
extern ElementFunction target_02011758, DestructSprite;
extern void ConstructArrayElements(void *array, unsigned count, unsigned size,
                                   ElementFunction *construct, ElementFunction *destruct);

extern void ConstructImageBuffer(CanvasSurface *);
extern void ConstructTilemap(BgLayer *);
extern void ConstructPalette(PaletteBuffer *);
extern void ConstructTask(void **virtualBase);
extern void *ConstructSceneBase(ShopScene *, u8 *vtables);
extern void *ConstructDisplayContainerB(SceneList *);
extern void *ConstructDisplayObjectB(void *widget);
extern void *ConstructSpriteB(MenuSprite *);
extern void *ConstructSoundPlayer(u8 *sound);
extern void *ConstructCaseBase(ShopCase *);
extern void *ConstructStagePlate(ShopStagePlate *);
extern void *ConstructShelf(Shelf *);
extern void *ConstructSavingWindow(MenuPromptSprite *);
extern void *ConstructMask(MenuMask *);
extern void *ConstructDisplayFade(SceneFade *);
extern void *ConstructEventProc(u8 *script);
extern void *ConstructKeyboard(Keyboard *);
extern void *ConstructTempoTiming(u8 *timing);

/* CShop's vtables: the base class construction table, the scene's own, the
 * one of its control (SceneBase.control) and the virtual base's. */
extern u8 target_021efd8c[], vtable_CShop_021f0420[], vtable_CShop[], vtable_CShop_021f04f0[];

#define CONSTRUCT_SPRITES(sprites) \
    ConstructArrayElements(sprites, SHOP_COUNT(sprites), sizeof(MenuSprite), \
                           target_02011758, DestructSprite)
/* A widget list and the sprites that follow it. */
#define CONSTRUCT_LIST(list, sprites) \
    ConstructDisplayContainerB(&(list)); \
    CONSTRUCT_SPRITES(sprites)

/* The constructor of CShop: the scene base, the images and tilemaps, every
 * widget list with its sprites, the case, the stage plate, the shelf and
 * the keyboard, then the members' starting values (the home view with the
 * blind open, zoom 1.0, no music).
 * Draft: the flag stores at the end are written out one by one as the retail
 * code does them (bits 0, 3 and 4 of flags and 0-2 of flags2 are cleared and
 * bit 2 of flags and bit 3 of flags2 set). */
void *ConstructShopScene(ShopScene *scene)
{
  u8 flags;

  ConstructTask(&scene->virtualBaseVtable);
  ConstructSceneBase(scene, target_021efd8c);
  scene->base.vtable = vtable_CShop_021f0420;
  scene->virtualBaseVtable = vtable_CShop_021f04f0;
  scene->base.control.vtable = vtable_CShop;
  ConstructArrayElements(scene->boothTopImages, SHOP_BOOTHS, sizeof(CanvasSurface), target_01ff81c4, DestructImageBuffer);
  ConstructArrayElements(scene->boothImages, SHOP_BOOTHS, sizeof(CanvasSurface), target_01ff81c4, DestructImageBuffer);
  ConstructImageBuffer(&scene->homeImage);
  ConstructImageBuffer(&scene->logoImage);
  ConstructImageBuffer(&scene->image2688);
  ConstructArrayElements(scene->boothTilemaps, SHOP_BOOTHS, sizeof(BgLayer), target_02008c18, DestructTilemap);
  ConstructTilemap(&scene->logoTilemap);
  ConstructTilemap(&scene->rackTilemap);
  ConstructTilemap(&scene->windowTilemap);
  ConstructTilemap(&scene->windowTilemap2);
  ConstructPalette(&scene->logoPalette);
  CONSTRUCT_LIST(scene->list275C, scene->sprites2834);
  ConstructDisplayObjectB(&scene->widget3DC4);
  CONSTRUCT_LIST(scene->homeList, scene->homeSprites);
  CONSTRUCT_LIST(scene->categoryList, scene->categorySprites);
  CONSTRUCT_LIST(scene->optionList, scene->optionSprites);
  CONSTRUCT_LIST(scene->list6954, scene->sprites6A2C);
  CONSTRUCT_LIST(scene->tabList, scene->tabSprites);
  CONSTRUCT_LIST(scene->entryList, scene->entrySprites);
  CONSTRUCT_LIST(scene->stageList, scene->stageTiles);
  CONSTRUCT_SPRITES(scene->stageMarks);
  CONSTRUCT_LIST(scene->dialogList, scene->dialogSprites);
  CONSTRUCT_LIST(scene->panelList, scene->panelSprites);
  CONSTRUCT_LIST(scene->pairList, scene->pairSprites);
  CONSTRUCT_LIST(scene->actionList, scene->actionButtons);
  CONSTRUCT_LIST(scene->secondaryActionList, scene->secondaryActionButtons);
  CONSTRUCT_LIST(scene->statList, scene->statSprites);
  ConstructCaseBase(&scene->itemPanel);
  CONSTRUCT_SPRITES(scene->itemSprites);
  CONSTRUCT_LIST(scene->scoreList, scene->scoreDigits);
  ConstructStagePlate(&scene->stagePlate);
  CONSTRUCT_SPRITES(scene->plateSprites);
  CONSTRUCT_LIST(scene->list17828, scene->sprites17900);
  CONSTRUCT_LIST(scene->slideList, scene->slideSprites);
  ConstructDisplayObjectB(&scene->pageWidget);
  ConstructDisplayObjectB(&scene->slotWidget);
  ConstructShelf(&scene->shelf);
  ConstructSavingWindow(&scene->promptSprite);
  ConstructMask(&scene->textWidget);
  ConstructDisplayFade(&scene->fade);
  ConstructSpriteB(&scene->sprite22168);
  ConstructEventProc(scene->script);
  ConstructKeyboard(&scene->keyboard);
  ConstructTempoTiming(scene->musicTiming);
  ConstructArrayElements(scene->musicSounds, SHOP_COUNT(scene->musicSounds), sizeof(scene->musicSounds[0]),
                         target_02005b54, DestructSoundPlayer);
  ConstructSoundPlayer(scene->sound2EA5C);
  scene->spriteSets[0].files[0] = 0;
  scene->spriteSets[0].files[1] = 0;
  scene->spriteSets[1].files[0] = 0;
  scene->spriteSets[1].files[1] = 0;
  scene->spriteSets[2].files[0] = 0;
  scene->spriteSets[2].files[1] = 0;
  scene->view = SHOP_VIEW_HOME_OPEN;
  scene->shownEntry = 0;
  scene->transitionFrames = 0;
  scene->flags2 |= SHOP_FLAG2_LAST_STAGES;
  flags = scene->flags;
  scene->flags &= 0xfe;
  scene->flags &= 0xf6 | SHOP_FLAG_04;
  scene->flags = flags & 0xe6 | SHOP_FLAG_04;
  flags = scene->flags2;
  scene->flags2 = flags & 0xfe;
  scene->flags2 = flags & 0xfc;
  scene->flags2 = flags & 0xf8;
  scene->zoomTarget = SHOP_ZOOM_1X;
  scene->zoom = SHOP_ZOOM_1X;
  scene->zoomStep = 0x200;
  scene->musicPlaying = 0;
  return scene;
}
