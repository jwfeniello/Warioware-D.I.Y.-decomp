/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpMakerSlotScreen ov008_021e08e0_usa_OpenCategoryRecordScreen
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
#define FillTilemapRange target_02008e20
#define SetEntryAnimation target_02011960
#define IsValidArchiveHeader target_0202da58
#define gSaveManagerHigh target_021cad24
#define gMessageBank target_021a2760
#define SetControlPositionAndRefresh target_0200ef44
#define LoadScreenTilemap target_02009380
#define GetMessageString target_0200c3cc
#define LoadBgPaletteSlot target_020085c0
#define LoadSceneResourceDefault target_02007a58
#define CloseControlIfOpen target_0200e4a4
#define GetSpriteShapeSizeIndex target_02007eb0
#define gNoCallback target_020bfc00
#define LoadCharacterGraphicsFile target_020088e0
#define DrawMakerSlotContents target_021e3244
#define LoadTwoResources target_0200136c
#define InitSceneMessageWindow target_02038de4
#define DrawEditorPromptBackground target_02038ca0
#define SetAnimationActive target_0200ee2c
#define ShowControlWithParams target_02012198
#define DrawMakerGameThumbnails target_021e2c6c
#define UpdateMakerSlotButtons target_021e2f18
#define PushControlAnimationKeyframe target_0200d840
#define UpdateAnimationTimer target_0200d814
#define SetSpriteAnimationIndex target_0200aa2c
#define ApplyDisplaySettings target_02003e9c
#define SetWidgetPosition target_0200e560
#define ShowMakerGameThumbnail target_021e2d8c
#define ResetScreenSettings target_02003b50
#define gPalettes target_021a0a6c
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef short s16;
extern "C" {
extern u8 gSaveManagerHigh[];
extern char target_021e64d4[];      /* "StudioB1.NCGR.P" */
/* Per kind, the slot screen's backgrounds: main BG0 and sub BG2. */
extern char *target_021e56f4[];
extern char *target_021e56d0[];
extern u8 target_0219f010[];        /* a main binary block (layout unknown) */
extern char target_021e63a4[];      /* "Menu/Studio" */
extern char target_021e5da6[];      /* gMakerMaticCategoryX */
extern char target_021e5da8[];      /* gMakerMaticCategoryY */
extern BgLayer target_021a0b5c;     /* gBgLayers[7], sub BG3 */
extern u8 gMessageBank[];
/* gSaveManager.workBuffers[1]: the creation given to the makers. */
extern u8 target_021b5d24[];
extern char target_021e64c4[];      /* "StudioB1.NCLR" */
extern SceneCallback gNoCallback;
void SetEntryAnimation(MakerMaticSprite *, int, int);
void SetControlPositionAndRefresh(MakerMaticSprite *, int, int);
int IsValidArchiveHeader(u8 *);
void LoadCharacterGraphicsFile(int, char *, int, int);
void DrawMakerSlotContents(MakerMatic *);
void LoadTwoResources(char *);
void FillTilemapRange(BgLayer *, int);
void SetControlVisibility(void *, int);
void InitSceneMessageWindow(MakerMatic *, u8 *);
void DrawEditorPromptBackground(MakerMatic *, CanvasSurface *, u8 *);
void LoadScreenTilemap(BgLayer *, char *, int, int);
void SetAnimationActive(MakerMaticSprite *, int);
void ShowControlWithParams(SceneFade *, int, int, int, int);
void DrawMakerGameThumbnails(MakerMatic *);
void UpdateMakerSlotButtons(MakerMatic *);
u8 *GetMessageString(u8 *, int);
void PushControlAnimationKeyframe(u8 *, int);
void UpdateAnimationTimer(u8 *);
void LoadBgPaletteSlot(int, int);
void LoadSceneResourceDefault(u8 *, char *, int);
void CloseControlIfOpen(MakerMaticSprite *);
void SetSpriteAnimationIndex(u8 *, int);
int GetSpriteShapeSizeIndex(int);
void ApplyDisplaySettings(ScreenSettings *);
void SetWidgetPosition(MakerMaticSprite *, int, int);
void ShowMakerGameThumbnail(MakerMatic *);
void ResetScreenSettings(ScreenSettings *);
}

/* SaveManagerHigh.writeRecord (wwdiy/save.h), from gSaveManagerHigh. */
#define HIGH_WRITE_RECORD 0xB2C
/* The slot data of `slot`, as bytes from the scene. */
#define SLOT_DATA(scene, slot) ((scene)->slotData[slot])

/* Sets the slot screen up: workBuffers[1] becomes the makers' creation,
 * the display, palettes and the kind's backgrounds are loaded, the
 * category button and cursor are put back at the kind's place, the chosen
 * slot's title bounces, only the slot screen's lists show (with the song
 * or comic preview of a filled record or comic slot), the slot label, the
 * slots' animations (empty or filled) and the back button's kind are set,
 * the screen fades in and the previews, buttons and texts are drawn. */
extern "C" void SetUpMakerSlotScreen(MakerMatic *scene) {
  s32 i;
  s32 layoutOffset;
  s32 cursorLayoutOffset;
  MakerMaticSprite *title;
  s32 empty;
  s32 slot;

  *(u8 **)(gSaveManagerHigh + HIGH_WRITE_RECORD) = target_021b5d24;
  ResetScreenSettings(gScreens);
  /* Byte offsets from gScreens: most of these fields are not named in
   * wwdiy/scene.h yet. */
  *(s32 *)((u8 *)gScreens + 0x10) = 0x17;        /* [0].layers: BG0-BG2, OBJ */
  *(s32 *)((u8 *)gScreens + 0x138) = 0x1F;       /* [1].layers: BG0-BG3, OBJ */
  *(s32 *)((u8 *)gScreens + 0x14C) = 1;
  *(s32 *)((u8 *)gScreens + 0x158) = 4;
  *(s32 *)((u8 *)gScreens + 0x188) = 5;
  *(s32 *)((u8 *)gScreens + 0x18C) = 2;
  *(s32 *)((u8 *)gScreens + 0x190) = 1;
  *(s32 *)((u8 *)gScreens + 0x194) = 3;
  *(s32 *)((u8 *)gScreens + 0x1E8) = 0;
  ApplyDisplaySettings(gScreens);
  LoadTwoResources(target_021e63a4);
  LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x14)) + (u8 *)gPalettes,
                  target_021e64c4, 0);
  LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x24)) + (u8 *)gPalettes,
                  target_021e64c4, 0);
  LoadCharacterGraphicsFile(0x34, target_021e64d4, 0, 1);
  LoadBgPaletteSlot(0x25, 0);
  LoadBgPaletteSlot(0x27, 0);
  LoadScreenTilemap(gBgLayers, target_021e56d0[gMakerMaticKind], 0, 0);
  LoadScreenTilemap(&gSubBg2, target_021e56f4[gMakerMaticKind], 0, 0);
  FillTilemapRange(&gMainBg1, 0U);
  FillTilemapRange(&gMainBg2, 0U);
  FillTilemapRange(&gSubBg0, 0U);
  FillTilemapRange(&gSubBg1, 0U);
  FillTilemapRange(&target_021a0b5c, 0U);
  gBgLayers[1].visible = 1;
  gBgLayers[2].visible = 1;
  gBgLayers[6].visible = 1;
  gBgLayers[7].visible = 1;
  layoutOffset = gMakerMaticKind << MAKERMATIC_LAYOUT_SHIFT;
  SetControlPositionAndRefresh((MakerMaticSprite *)((gMakerMaticKind * MAKERMATIC_SPRITE_SIZE) + (u8 *)scene->categories),
                  *(short *)(target_021e5da6 + layoutOffset),
                  *(short *)(target_021e5da8 + layoutOffset));
  cursorLayoutOffset = gMakerMaticKind << MAKERMATIC_LAYOUT_SHIFT;
  SetControlPositionAndRefresh(&scene->categories[MAKERMATIC_CATEGORY_CURSOR], *(short *)(target_021e5da6 + cursorLayoutOffset),
                  *(short *)(target_021e5da8 + cursorLayoutOffset));
  i = 0;
  do {
    title = (MakerMaticSprite *)(((i + MAKERMATIC_SLOT_TITLE) * MAKERMATIC_SPRITE_SIZE) + (u8 *)scene->slots);
    UpdateAnimationTimer((u8 *)title + MAKERMATIC_MOTION_OFFSET);
    SetWidgetPosition(title, 0, 0);
    i += 1;
  } while (i < MAKERMATIC_SLOTS);
  /* Indexed from the array start as bytes, as the retail code computes it. */
  PushControlAnimationKeyframe(((MakerMaticSprite *)((u8 *)scene + MAKERMATIC_OFFSET(slots)))[gMakerMaticSlot + MAKERMATIC_SLOT_TITLE].motion,
                               MAKERMATIC_TITLE_BOUNCE);
  SetControlVisibility(&scene->categoryList, 0);
  SetControlVisibility(&scene->list23714, 0);
  SetControlVisibility(&scene->slotButtonList, 1);
  SetEntryAnimation(&scene->slotButtons[MAKERMATIC_SLOT_BACK], 0, gMakerMaticKind + 1);
  SetAnimationActive(&scene->slotButtons[MAKERMATIC_SLOT_BACK], 1);
  CloseControlIfOpen(&scene->slotButtons[MAKERMATIC_SLOT_OK]);
  CloseControlIfOpen(&scene->slotButtons[MAKERMATIC_SLOT_CANCEL]);
  SetControlVisibility(&scene->slotButtons[MAKERMATIC_SLOT_EDIT], 1);
  SetControlVisibility(&scene->slotList, 1);
  SetControlVisibility(&scene->lengthList, 0);
  SetControlVisibility(&scene->shortList, 0);
  SetControlVisibility(&scene->longList, 0);
  SetControlVisibility(&scene->patternList, 0);
  SetControlVisibility(&scene->comicList, 0);
  switch (gMakerMaticKind) {
  case MAKERMATIC_KIND_RECORD:
    SetControlVisibility(&scene->patternList,
                    IsValidArchiveHeader(SLOT_DATA(scene, gMakerMaticSlot)));
    break;
  case MAKERMATIC_KIND_COMIC:
    SetControlVisibility(&scene->comicList,
                    IsValidArchiveHeader(SLOT_DATA(scene, gMakerMaticSlot)));
    break;
  }
  switch (gMakerMaticKind) {
  case MAKERMATIC_KIND_GAME:
    gMakerMaticLabel = gMakerMaticSlot + MAKERMATIC_LABEL_GAME;
    break;
  case MAKERMATIC_KIND_RECORD:
    gMakerMaticLabel = gMakerMaticSlot + MAKERMATIC_LABEL_RECORD;
    break;
  case MAKERMATIC_KIND_COMIC:
    gMakerMaticLabel = gMakerMaticSlot + MAKERMATIC_LABEL_COMIC;
    break;
  }
  SetSpriteAnimationIndex(scene->slotButtons[MAKERMATIC_SLOT_LABEL].image, (s16)(gMakerMaticLabel + MAKERMATIC_LABEL_ANIMATION));
  slot = 0;
  do {
    if (IsValidArchiveHeader(SLOT_DATA(scene, slot)) == 0) {
      empty = 1;
    } else {
      empty = 0;
    }
    SetEntryAnimation((MakerMaticSprite *)((slot * MAKERMATIC_SPRITE_SIZE) + (u8 *)scene->slots), 0,
                    (gMakerMaticKind * MAKERMATIC_SLOT_ANIMATIONS) + empty);
    slot += 1;
  } while (slot < MAKERMATIC_SLOTS);
  SetEntryAnimation(&scene->slotButtons[MAKERMATIC_SLOT_9], 0, gMakerMaticKind);
  ShowControlWithParams(&scene->fade, SCENE_FADE_IN, 0x10, 1, 1U);
  scene->fade.done = gNoCallback;
  DrawMakerGameThumbnails(scene);
  ShowMakerGameThumbnail(scene);
  UpdateMakerSlotButtons(scene);
  DrawMakerSlotContents(scene);
  InitSceneMessageWindow(scene,
                  GetMessageString(gMessageBank, gMakerMaticKind + MAKERMATIC_HELP_SLOTS));
  DrawEditorPromptBackground(scene, &scene->messageImage,
                  GetMessageString(gMessageBank, gMakerMaticKind + MAKERMATIC_MSG_WHICH));
  *(s32 *)(target_0219f010 + 0xD8) = 0;
  *(s8 *)(target_0219f010 + 0xD3) = 0;
}
