/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenCategorySelectionScreen ov008_021dfd6c_usa_OpenCategorySelectionScreen
#define gScreens target_020c94f4
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define EnableButtonAndRefresh target_0200e47c
#define LoadScreenTilemap target_02009380
#define SetEntryAnimation target_02011960
#define gSaveManager target_021a2d24
#define SetControlPositionAndRefresh target_0200ef44
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define gMessageBank target_021a2760
#define gSaveManagerHigh target_021cad24
#define gNoCallback target_020bfc00
#define ResetScreenSettings target_02003b50
#define CheckFileExistsWhenIdle target_0200604c
#define StartScreenFadeOnce target_02005f30
#define CommitSaveWithWorkerSync target_0202c25c
#define ShowControlWithParams target_02012198
#define LoadTwoResources target_0200136c
#define ResetMenuSoundState target_02005f8c
#define PlaySoundEffect target_02005ba4
#define IsStorageFlag2Clear target_02039df4
#define InitSceneMessageWindow target_02038de4
#define LoadCharacterGraphicsFile target_020088e0
#define ApplyDisplaySettings target_02003e9c
#define GetMessageString target_0200c3cc
#define FillTilemapRange target_02008e20
#define LoadBgPaletteSlot target_020085c0
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
extern "C" {
extern char target_021e5da8[];   /* gMakerMaticCategoryY */
extern u8 target_020ca010[];     /* probably the menu music player */
extern char target_021e63d0[];   /* "StudioB0.NCGR.P" */
extern u8 gMessageBank[];
extern char target_021e5da6[];   /* gMakerMaticCategoryX */
extern u8 gSaveManagerHigh[];
extern u8 gSaveManager[];
extern char target_021e63f0[];   /* "Studio0.NSCR" */
extern char target_021e6400[];   /* "Studio2.NSCR" */
extern SceneCallback gNoCallback;
extern char target_021e63a4[];   /* "Menu/Studio" */
extern char target_021e6410[];   /* "Studio1.NSCR" */
extern char target_021e63b0[];   /* "StudioB0.NCLR" */
/* data_0219f010: a main binary block (layout unknown; HOME_SYSTEM_BUSY of
 * wwdiy/record_home.h is its byte 0xD3). */
extern u8 target_0219f010[];
void ResetScreenSettings(ScreenSettings *);
void LoadScreenTilemap(BgLayer *, char *, int, int);
void SetAnimationActive(MakerMaticSprite *, int);
void CheckFileExistsWhenIdle(u8 *, int);
void StartScreenFadeOnce(u8 *, int);
void SetControlPositionAndRefresh(MakerMaticSprite *, int, int);
void SetControlVisibility(void *, int);
int GetSpriteShapeSizeIndex(int);
void SetEntryAnimation(MakerMaticSprite *, int, int);
void CommitSaveWithWorkerSync(u8 *);
void ShowControlWithParams(SceneFade *, int, int, int, int);
void LoadTwoResources(char *);
void ResetMenuSoundState(u8 *, int);
void PlaySoundEffect(u8 *, int);
int IsStorageFlag2Clear();
void InitSceneMessageWindow(MakerMatic *, u8 *);
void LoadSceneResourceDefault(u8 *, char *, int);
void LoadCharacterGraphicsFile(int, char *, int, int);
void ApplyDisplaySettings(ScreenSettings *);
void EnableButtonAndRefresh(MakerMaticSprite *);
u8 *GetMessageString(u8 *, int);
void FillTilemapRange(BgLayer *, int);
void LoadBgPaletteSlot(int, int);
}

/* SaveManagerHigh.dirty and SaveRecord.unknown06b6 (wwdiy/save.h), as byte
 * offsets from the symbols the code loads. */
#define HIGH_DIRTY 0xB08
#define SAVE_CAN_MAKE 0x6b6
/* Byte 0xD8 of data_0219f010 is set to this on the category screen and to
 * 0 elsewhere (meaning unknown). */
#define SYSTEM_D8_CATEGORY 0x1E
/* Sound played on sounds[1] when the music starts. */
#define MAKERMATIC_SOUND_CATEGORY_MUSIC 0x139

/* Shows the category screen: saves if the save changed, sets the display
 * and backgrounds, picks the first kind from the chosen one on that the
 * save allows (none: the game, with the cursor hidden), puts the chosen
 * button and the cursor at the kind's place, resets the decorations, shows
 * only the category list, fades in, starts the music and shows the kind's
 * help text. */
extern "C" void OpenCategorySelectionScreen(MakerMatic *scene) {
  s32 layoutOffset;
  s32 cursorLayoutOffset;

  if (*(u8 *)(gSaveManagerHigh + HIGH_DIRTY) != 0) {
    CommitSaveWithWorkerSync(gSaveManager);
  }
  ResetScreenSettings(gScreens);
  /* Byte offsets from gScreens: most of these fields are not named in
   * wwdiy/scene.h yet. */
  *(s32 *)((u8 *)gScreens + 0x10) = SCREEN_LAYER_BG0 | SCREEN_LAYER_OBJ;   /* [0].layers */
  *(s32 *)((u8 *)gScreens + 0x138) = 0x17;                                 /* [1].layers */
  *(s32 *)((u8 *)gScreens + 0x14C) = 1;
  *(s32 *)((u8 *)gScreens + 0x158) = 4;
  *(s32 *)((u8 *)gScreens + 0x170) = 1;
  *(s32 *)((u8 *)gScreens + 0x18C) = 2;
  *(s32 *)((u8 *)gScreens + 0x190) = 1;
  *(s32 *)((u8 *)gScreens + 0x194) = 0;
  *(s32 *)((u8 *)gScreens + 0x1E8) = 8;
  ApplyDisplaySettings(gScreens);
  LoadTwoResources(target_021e63a4);
  LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x14)) + (u8 *)gPalettes,
                  target_021e63b0, 0);
  LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x24)) + (u8 *)gPalettes,
                  target_021e63b0, 0);
  LoadCharacterGraphicsFile(0x34, target_021e63d0, 0, 1);
  LoadScreenTilemap(gBgLayers, target_021e63f0, 0, 0);
  LoadScreenTilemap(&gSubBg0, target_021e6400, 0, 0);
  LoadScreenTilemap(&gSubBg2, target_021e6410, 0, 0);
  FillTilemapRange(&gSubBg1, 0U);
  LoadBgPaletteSlot(0x25, 0);
  u8 *save = gSaveManager;
  for (; gMakerMaticKind < MAKERMATIC_KINDS; ++gMakerMaticKind) {
    if ((save + gMakerMaticKind)[SAVE_CAN_MAKE])
      break;
  }
  if (gMakerMaticKind == MAKERMATIC_KINDS) {
    gMakerMaticKind = MAKERMATIC_KIND_GAME;
    SetControlVisibility(&scene->categories[MAKERMATIC_CATEGORY_CURSOR], 0);
  }
  /* The chosen kind's record of the layout table, by byte offset. */
  layoutOffset = gMakerMaticKind << MAKERMATIC_LAYOUT_SHIFT;
  SetControlPositionAndRefresh((MakerMaticSprite *)((gMakerMaticKind * MAKERMATIC_SPRITE_SIZE) + (u8 *)scene->categories),
                  *(short *)(target_021e5da6 + layoutOffset),
                  *(short *)(target_021e5da8 + layoutOffset));
  cursorLayoutOffset = gMakerMaticKind << MAKERMATIC_LAYOUT_SHIFT;
  SetControlPositionAndRefresh(&scene->categories[MAKERMATIC_CATEGORY_CURSOR], *(short *)(target_021e5da6 + cursorLayoutOffset),
                  *(short *)(target_021e5da8 + cursorLayoutOffset));
  SetEntryAnimation(&scene->categories[MAKERMATIC_CATEGORY_DECOR + 1], 0, 0);
  SetEntryAnimation(&scene->categories[MAKERMATIC_CATEGORY_DECOR + 2], 0, 0);
  SetEntryAnimation(&scene->categories[MAKERMATIC_CATEGORY_DECOR + 3], 0, 0);
  EnableButtonAndRefresh(&scene->categories[MAKERMATIC_CATEGORY_DECOR]);
  EnableButtonAndRefresh(&scene->categories[MAKERMATIC_CATEGORY_DECOR + 1]);
  EnableButtonAndRefresh(&scene->categories[MAKERMATIC_CATEGORY_DECOR + 2]);
  EnableButtonAndRefresh(&scene->categories[MAKERMATIC_CATEGORY_DECOR + 3]);
  SetAnimationActive(&scene->categories[MAKERMATIC_CATEGORY_DECOR], 0);
  SetAnimationActive(&scene->categories[MAKERMATIC_CATEGORY_DECOR + 1], 0);
  SetAnimationActive(&scene->categories[MAKERMATIC_CATEGORY_DECOR + 2], 0);
  SetAnimationActive(&scene->categories[MAKERMATIC_CATEGORY_DECOR + 3], 0);
  SetControlVisibility(&scene->categoryList, 1);
  SetControlVisibility(&scene->list23714, 0);
  SetControlVisibility(&scene->slotButtonList, 0);
  SetControlVisibility(&scene->slotList, 0);
  SetControlVisibility(&scene->shortList, 0);
  SetControlVisibility(&scene->longList, 0);
  SetControlVisibility(&scene->patternList, 0);
  SetControlVisibility(&scene->comicList, 0);
  ShowControlWithParams(&scene->fade, SCENE_FADE_IN, 0x10, 1, 1U);
  scene->fade.done = gNoCallback;
  CheckFileExistsWhenIdle(target_020ca010, MAKERMATIC_MUSIC_CATEGORY_FILE);
  if (IsStorageFlag2Clear() != 0) {
    StartScreenFadeOnce(target_020ca010, MAKERMATIC_MUSIC_CATEGORY);
    PlaySoundEffect(scene->sounds[1], MAKERMATIC_SOUND_CATEGORY_MUSIC);
  } else {
    ResetMenuSoundState(target_020ca010, MAKERMATIC_MUSIC_FADE_FRAMES);
  }
  InitSceneMessageWindow(scene,
                  GetMessageString(gMessageBank, gMakerMaticKind + MAKERMATIC_HELP_CATEGORY));
  *(s32 *)(target_0219f010 + 0xD8) = SYSTEM_D8_CATEGORY;
  *(s8 *)(target_0219f010 + 0xD3) = 1;
}
