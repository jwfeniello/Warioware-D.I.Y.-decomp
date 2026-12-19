/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpMakerMaticScreen ov008_021df038_usa_Function
#define AddDisplayChild target_02010eb0
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define LoadScreenTilemap target_02009380
#define AttachSpriteWidgetToVector target_020114b0
#define SetEntryAnimation target_02011960
#define PushShownMotionKeyframe target_0200d75c
#define gMessageBank target_021a2760
#define gBgLayers target_021a0ad0
#define SetSlideInFromRight target_0200f5e0
#define GetMessageString target_0200c3cc
#define DrawMakerLabelText target_021e2b20
#define SetSlideInFromBottom target_0200f610
#define LoadMessageBank target_0200c2e0
#define SetRomDirectory target_0200136c
#define LoadPaletteFileForTarget target_02007f08
#define FreeHeapLocked target_0200274c
#define SetSlideInFromLeft target_0200f67c
#define PlaceDisplayObjectAt target_0200ef78
#define PushAnimationChangeKeyframe target_0200d730
#define gNoCallback target_020bfc00
#define gSaveManager target_021a2d24
#define ReleaseSceneResources_021dfc30 target_021dfc30
#define InitializeScenePromptControls target_02035678
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define LoadCharacterGraphicsFile target_020088e0
#define LoadObjCharFile target_0200aff0
#define ResetBackgroundLayers target_02009b20
#define AllocateTilemapCells target_02008d08
#define ClearAllBgLayers target_02009b8c
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define LoadCanvasCharFileWithFormat target_01ff8540
#define SetSlideInFromBottomLeft target_0200f640
#define IsSaveFlag2Clear target_02039df4
#define MoveLeftThen target_0200f3b4
#define SetSpriteAnimParams target_020118bc
#define StartDisplayFade target_02012198
#define LoadKeyboard target_0203ac8c
#define InitCanvasSurface target_01ff82f0
#define OpenCategorySelectionScreen target_021dfd6c
#define str_Menu_Studio target_021e63a4
#define str_StudioB0_NCLR target_021e63b0
#define str_StudioO_NCLR target_021e63c0
#define str_StudioB0_NCGR_P target_021e63d0
#define str_StudioO_NCGR_P target_021e63e0
#define str_Studio0_NSCR target_021e63f0
#define str_Studio2_NSCR target_021e6400
#define str_Studio1_NSCR target_021e6410
#define str_StudioCanvas_NSCR target_021e6420
#define str_StudioBack0_NSCR target_021e6434
#define str_Studio_NCER_P target_021e6448
#define str_Studio_NANR_P target_021e6458
#define str_Menu_Misc_ov008 target_021e6468
#define str_MBaseBWindow0_NCGR_ov008 target_021e6474
#define str_MBaseWindow0_NSCR_ov008 target_021e6488
#define str_MBaseWindow1_NSCR_ov008 target_021e649c
#define str_MBaseWindow2_NSCR_ov008 target_021e64b0
#define SetUpMakerMaticScreen_data_021e39c8 target_021e39c8
#define SetUpMakerMaticScreen_data_021e3e48 target_021e3e48
#define SetUpMakerMaticScreen_data_021e46c8 target_021e46c8
#define SetUpMakerMaticScreen_data_021e37c8 target_021e37c8
#define gPalettes target_021a0a6c
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" {
void ReleaseSceneResources_021dfc30(MakerMatic *);
void InitializeScenePromptControls(MakerMatic *);
void LoadMessageBank(u8 *, s32);
void ResetScreenSettings(ScreenSettings *);
void ApplyDisplaySettings(ScreenSettings *);
void SetRomDirectory(char *);
void LoadPaletteFileForTarget(PaletteBuffer *, s32, char *, s32);
void LoadCharacterGraphicsFile(s32, char *, s32, s32);
void LoadObjCharFile(s32, char *, s32, s32);
void ResetBackgroundLayers(BgLayer *);
void AllocateTilemapCells(BgLayer *, s32);
void ClearAllBgLayers(BgLayer *);
void LoadScreenTilemap(BgLayer *, char *, s32, s32);
void FreeHeapLocked(void *);
void *LoadCellBankFile(s32 *, char *, s32);
void *LoadAnimationBankFile(s32 *, char *, s32);
void LoadCanvasCharFileWithFormat(CanvasSurface *, char *, s32, s32);
void AttachSpriteWidgetToVector(SceneList *, MakerMaticSprite *, u8 *, s32, u8 *, s32, s32, s32);
void SetSlideInFromBottomLeft(MakerMaticSprite *, s32);
void SetSlideInFromRight(MakerMaticSprite *, s32);
void SetSlideInFromLeft(MakerMaticSprite *, s32);
void SetSlideInFromBottom(MakerMaticSprite *, s32);
void PlaceDisplayObjectAt(MakerMaticSprite *, MakerMaticSprite *);
s32 IsSaveFlag2Clear(void);
void SetEntryAnimation(MakerMaticSprite *, s32, s32);
void MoveLeftThen(MakerMaticSprite *, s32, s32, u8 *, unsigned long long);
void SetSpriteAnimParams(MenuPromptSprite *, s32, s32, s32);
void SetControlVisibility(void *, s32);
void AddDisplayChild(SceneList *, void *);
void StartDisplayFade(SceneFade *, s32, s32, s32, s32);
void LoadKeyboard(Keyboard *, s32, s32, s32, s32);
s32 GetMessageString(u8 *, s32);
void DrawMakerLabelText(MakerMatic *, MakerMaticSprite *, s32);
void PushShownMotionKeyframe(u8 *, s32, s32, s32, s32, s32);
void PushAnimationChangeKeyframe(u8 *, s32, s32);
void InitCanvasSurface(CanvasSurface *, s32, s32);
void OpenCategorySelectionScreen(MakerMatic *);

extern u8 gMessageBank[];
/* File names (Menu/Studio unless noted). */
extern char str_Menu_Studio[];   /* "Menu/Studio" */
extern char str_StudioB0_NCLR[];   /* "StudioB0.NCLR" */
extern char str_StudioO_NCLR[];   /* "StudioO.NCLR" */
extern char str_StudioB0_NCGR_P[];   /* "StudioB0.NCGR.P" */
extern char str_StudioO_NCGR_P[];   /* "StudioO.NCGR.P" */
extern char str_Studio0_NSCR[];   /* "Studio0.NSCR" */
extern char str_Studio2_NSCR[];   /* "Studio2.NSCR" */
extern char str_Studio1_NSCR[];   /* "Studio1.NSCR" */
extern char str_StudioCanvas_NSCR[];   /* "StudioCanvas.NSCR" */
extern char str_StudioBack0_NSCR[];   /* "StudioBack0.NSCR" */
extern char str_Studio_NCER_P[];   /* "Studio.NCER.P" */
extern char str_Studio_NANR_P[];   /* "Studio.NANR.P" */
extern char str_Menu_Misc_ov008[];   /* "Menu/Misc" */
extern char str_MBaseBWindow0_NCGR_ov008[];   /* "MBaseBWindow0.NCGR" */
extern char str_MBaseWindow0_NSCR_ov008[];   /* "MBaseWindow0.NSCR" */
extern char str_MBaseWindow1_NSCR_ov008[];   /* "MBaseWindow1.NSCR" */
extern char str_MBaseWindow2_NSCR_ov008[];   /* "MBaseWindow2.NSCR" */
/* The layout tables of the sprite arrays (0x40-byte records). */
extern u8 target_021e5da4[];     /* categories */
extern u8 target_021e6064[];     /* slotButtons */
extern u8 target_021e5c64[];     /* slots */
extern u8 target_021e5b64[];     /* lengthSprites */
extern u8 SetUpMakerMaticScreen_data_021e39c8[];     /* shortMarks */
extern u8 SetUpMakerMaticScreen_data_021e3e48[];     /* longMarks */
extern u8 SetUpMakerMaticScreen_data_021e46c8[];     /* patternSprites */
extern u8 SetUpMakerMaticScreen_data_021e37c8[];     /* comicSprites */
extern SceneCallback gNoCallback;
/* gSaveManager.record (wwdiy/save.h): the three bytes from 0x6B6, one per
 * kind, that allow making it (SaveRecord.gameMakerOpen-06b8). */
struct MakerMaticSaveFlags { u8 pad[0x6b6]; u8 canMake[MAKERMATIC_KINDS]; };
extern MakerMaticSaveFlags gSaveManager;
}

/* The scene's control as the receiver of its callbacks: the scene seen as
 * its second base class, at 0x38 (static_cast keeps the null check of the
 * retail code). */
struct Base0_{u8 b[0x38];};struct Base1_{u8 c;};struct Derived_:Base0_,Base1_{};
#define RECEIVER(a) ((u8 *)static_cast<Base1_ *>((Derived_ *)(a)))

/* Sets the screen up: loads the messages (banks 3 and 4), sets both
 * screens' display settings, loads Menu/Studio's palettes, characters and
 * backgrounds, the sprite files and the prompt window files, builds every
 * sprite array from its layout table, places the controls that slide in,
 * attaches the lists to the scene's control, shows only the category
 * screen, lays the keyboard out, draws the category buttons' labels, greys
 * out the kinds the save does not allow yet, and opens the category
 * screen. */
extern "C" void SetUpMakerMaticScreen(MakerMatic *scene)
{
    ReleaseSceneResources_021dfc30(scene);
    InitializeScenePromptControls(scene);
    LoadMessageBank(gMessageBank, MAKERMATIC_MESSAGE_BANK);
    LoadMessageBank(gMessageBank, MAKERMATIC_HELP_BANK);
    ResetScreenSettings(gScreens);
    /* Byte offsets from gScreens: most of these fields are not named in
     * wwdiy/scene.h yet. */
    *(s32 *)((u8 *)gScreens + 0x10) = SCREEN_LAYER_BG0 | SCREEN_LAYER_OBJ;   /* [0].layers */
    *(s32 *)((u8 *)gScreens + 0x138) = 0x17;                                 /* [1].layers */
    *(s32 *)((u8 *)gScreens + 0x14c) = 1;
    *(s32 *)((u8 *)gScreens + 0x158) = 1;
    *(s32 *)((u8 *)gScreens + 0x170) = 1;
    *(s32 *)((u8 *)gScreens + 0x18c) = 2;
    *(s32 *)((u8 *)gScreens + 0x190) = 1;
    *(s32 *)((u8 *)gScreens + 0x194) = 0;
    ApplyDisplaySettings(gScreens);
    SetRomDirectory(str_Menu_Studio);
    LoadPaletteFileForTarget(gPalettes, 0x34, str_StudioB0_NCLR, 0);
    LoadPaletteFileForTarget(gPalettes, 0x38, str_StudioO_NCLR, 0);
    LoadCharacterGraphicsFile(0x34, str_StudioB0_NCGR_P, 0, 1);
    LoadObjCharFile(0x30, str_StudioO_NCGR_P, 0, 1);
    ResetBackgroundLayers(gBgLayers);
    AllocateTilemapCells(&gSubBg1, 3);
    ClearAllBgLayers(gBgLayers);
    LoadScreenTilemap(gBgLayers, str_Studio0_NSCR, 0, 0);
    LoadScreenTilemap(&gSubBg0, str_Studio2_NSCR, 0, 0);
    LoadScreenTilemap(&gSubBg2, str_Studio1_NSCR, 0, 0);
    gBgLayers[0].visible = 1;
    gBgLayers[4].visible = 1;
    gBgLayers[5].visible = 1;
    gBgLayers[6].visible = 1;
    LoadScreenTilemap(&scene->canvasFrame, str_StudioCanvas_NSCR, 0, 0);
    LoadScreenTilemap(&scene->backTilemap, str_StudioBack0_NSCR, 0, 0);
    if (scene->spriteFiles.files[0] != 0) {
        FreeHeapLocked(scene->spriteFiles.files[0]);
        scene->spriteFiles.files[0] = 0;
    }
    if (scene->spriteFiles.files[1] != 0) {
        FreeHeapLocked(scene->spriteFiles.files[1]);
        scene->spriteFiles.files[1] = 0;
    }
    scene->spriteFiles.files[0] = LoadCellBankFile(&scene->spriteFiles.cells, str_Studio_NCER_P, 1);
    scene->spriteFiles.files[1] = LoadAnimationBankFile(&scene->spriteFiles.animations, str_Studio_NANR_P, 1);
    SetRomDirectory(str_Menu_Misc_ov008);
    LoadCanvasCharFileWithFormat(&scene->messageImage, str_MBaseBWindow0_NCGR_ov008, 0, 0);
    LoadScreenTilemap(&scene->windowFrames[0], str_MBaseWindow0_NSCR_ov008, 0, 0);
    LoadScreenTilemap(&scene->windowFrames[1], str_MBaseWindow1_NSCR_ov008, 0, 0);
    LoadScreenTilemap(&scene->windowFrames[2], str_MBaseWindow2_NSCR_ov008, 0, 0);

    AttachSpriteWidgetToVector(&scene->categoryList, scene->categories, target_021e5da4, MAKERMATIC_CATEGORY_SPRITES, RECEIVER(scene), scene->spriteFiles.cells, scene->spriteFiles.animations, 0);
    AttachSpriteWidgetToVector(&scene->slotButtonList, scene->slotButtons, target_021e6064, MAKERMATIC_SLOT_BUTTONS, RECEIVER(scene), scene->spriteFiles.cells, scene->spriteFiles.animations, 0);
    AttachSpriteWidgetToVector(&scene->slotList, scene->slots, target_021e5c64, MAKERMATIC_SLOT_SPRITES, RECEIVER(scene), scene->spriteFiles.cells, scene->spriteFiles.animations, 0);
    AttachSpriteWidgetToVector(&scene->lengthList, scene->lengthSprites, target_021e5b64, MAKERMATIC_LENGTH_SPRITES, RECEIVER(scene), scene->spriteFiles.cells, scene->spriteFiles.animations, 0);
    AttachSpriteWidgetToVector(&scene->shortList, scene->shortMarks, SetUpMakerMaticScreen_data_021e39c8, MAKERMATIC_SHORT_MARKS, RECEIVER(scene), scene->spriteFiles.cells, scene->spriteFiles.animations, 0);
    AttachSpriteWidgetToVector(&scene->longList, scene->longMarks, SetUpMakerMaticScreen_data_021e3e48, MAKERMATIC_LONG_MARKS, RECEIVER(scene), scene->spriteFiles.cells, scene->spriteFiles.animations, 0);
    AttachSpriteWidgetToVector(&scene->patternList, scene->patternSprites, SetUpMakerMaticScreen_data_021e46c8, MAKERMATIC_PATTERN_SPRITES, RECEIVER(scene), scene->spriteFiles.cells, scene->spriteFiles.animations, 0);
    AttachSpriteWidgetToVector(&scene->comicList, scene->comicSprites, SetUpMakerMaticScreen_data_021e37c8, MAKERMATIC_COMIC_SPRITES, RECEIVER(scene), scene->spriteFiles.cells, scene->spriteFiles.animations, 0);

    /* The slot screen's buttons slide in from below and the sides. */
    SetSlideInFromBottomLeft(&scene->slotButtons[MAKERMATIC_SLOT_BACK], 0x20);
    SetSlideInFromRight(&scene->slotButtons[MAKERMATIC_SLOT_OK], 0x30);
    SetSlideInFromLeft(&scene->slotButtons[MAKERMATIC_SLOT_CANCEL], 0x30);
    SetSlideInFromRight(&scene->slotButtons[MAKERMATIC_SLOT_NEW], 0x30);
    SetSlideInFromRight(&scene->slotButtons[MAKERMATIC_SLOT_EDIT], 0x30);
    SetSlideInFromBottom(&scene->slotButtons[MAKERMATIC_SLOT_DELETE], 0x20);
    SetSlideInFromBottom(&scene->slotButtons[MAKERMATIC_SLOT_COPY], 0x20);
    SetSlideInFromBottom(&scene->slotButtons[MAKERMATIC_SLOT_IMPORT], 0x20);
    SetSlideInFromLeft(&scene->slotButtons[MAKERMATIC_SLOT_COPY_HERE], 0x30);
    SetSlideInFromRight(&scene->slotButtons[MAKERMATIC_SLOT_COPY_CANCEL], 0x30);

    scene->slotButtonList.receiver = RECEIVER(scene);
    scene->slotButtonList.step = gNoCallback;
    PlaceDisplayObjectAt(&scene->categories[MAKERMATIC_CATEGORY_CURSOR], (MakerMaticSprite *)((u8 *)scene->categories + gMakerMaticKind * MAKERMATIC_SPRITE_SIZE));
    SetEntryAnimation(&scene->categories[MAKERMATIC_CATEGORY_MUSIC], 0, IsSaveFlag2Clear());
    {
        SceneCallback callback = gMakerMaticCallbacks[MAKERMATIC_CB_SHOW_LABEL];
        callback.adjust -= SCENE_CALLBACK_ADJUST;
        SceneCallback *callbackPointer = &callback;
        MoveLeftThen(&scene->slotButtons[MAKERMATIC_SLOT_LABEL], 0x48, 8, RECEIVER(scene), *(unsigned long long *)callbackPointer);
    }
    PlaceDisplayObjectAt(&scene->slots[MAKERMATIC_SLOT_CURSOR], (MakerMaticSprite *)((u8 *)scene->slots + gMakerMaticSlot * MAKERMATIC_SPRITE_SIZE));
    SetSpriteAnimParams(&scene->promptSprite, scene->spriteFiles.cells, scene->spriteFiles.animations, 0);
    scene->promptSprite.sprite.x = 0x80;
    scene->promptSprite.sprite.y = 0x6c;
    scene->promptSprite.sprite.receiver = RECEIVER(scene);
    SetControlVisibility(&scene->promptSprite, 0);
    scene->fade.receiver = RECEIVER(scene);
    scene->fade.flag21 = 1;

    AddDisplayChild(&scene->base.control, &scene->categoryList);
    AddDisplayChild(&scene->base.control, &scene->list23714);
    AddDisplayChild(&scene->base.control, &scene->slotButtonList);
    AddDisplayChild(&scene->base.control, &scene->slotList);
    AddDisplayChild(&scene->base.control, &scene->lengthList);
    AddDisplayChild(&scene->base.control, &scene->shortList);
    AddDisplayChild(&scene->base.control, &scene->longList);
    AddDisplayChild(&scene->base.control, &scene->patternList);
    AddDisplayChild(&scene->base.control, &scene->comicList);
    AddDisplayChild(&scene->base.control, &scene->promptSprite);
    AddDisplayChild(&scene->base.control, &scene->base.widgets[0]);
    AddDisplayChild(&scene->base.control, &scene->keyboard);
    AddDisplayChild(&scene->base.control, &scene->base.promptList);
    AddDisplayChild(&scene->base.control, &scene->fade);

    SetControlVisibility(&scene->categoryList, 1);
    SetControlVisibility(&scene->list23714, 0);
    SetControlVisibility(&scene->slotButtonList, 0);
    SetControlVisibility(&scene->slotList, 0);
    SetControlVisibility(&scene->lengthList, 0);
    SetControlVisibility(&scene->shortList, 0);
    SetControlVisibility(&scene->longList, 0);
    SetControlVisibility(&scene->patternList, 0);
    SetControlVisibility(&scene->comicList, 0);
    StartDisplayFade(&scene->fade, SCENE_FADE_IN, 0x10, 1, 1);
    scene->fade.done = gNoCallback;
    LoadKeyboard(&scene->keyboard, 0x370, 0xc, 0x68, 0x34);
    scene->keyboard.list.receiver = RECEIVER(scene);
    SetControlVisibility(&scene->keyboard, 0);
    scene->keyboard.allowBlank = 0;

    /* The game button is drawn with "This slot is empty." in its second
     * animation first, then each button gets its label. */
    SetEntryAnimation(&scene->categories[MAKERMATIC_CATEGORY_GAME], 1, 0);
    DrawMakerLabelText(scene, &scene->categories[MAKERMATIC_CATEGORY_GAME], GetMessageString(gMessageBank, MAKERMATIC_MSG_SLOT_EMPTY));
    SetEntryAnimation(&scene->categories[MAKERMATIC_CATEGORY_GAME], 0, 0);
    SetEntryAnimation(&scene->categories[MAKERMATIC_CATEGORY_COMIC], 0, 0);
    SetEntryAnimation(&scene->categories[MAKERMATIC_CATEGORY_RECORD], 0, 0);

    PushShownMotionKeyframe(scene->categories[MAKERMATIC_CATEGORY_DECOR].motion, 0, -1, 0, -0x2d, 5);
    PushShownMotionKeyframe(scene->categories[MAKERMATIC_CATEGORY_DECOR].motion, 0xf, -1, 0, 0, 5);
    PushShownMotionKeyframe(scene->categories[MAKERMATIC_CATEGORY_DECOR + 1].motion, 0, -1, -0x50, 0, 7);
    PushShownMotionKeyframe(scene->categories[MAKERMATIC_CATEGORY_DECOR + 1].motion, 0xf, -1, 0, 0, 7);
    PushShownMotionKeyframe(scene->categories[MAKERMATIC_CATEGORY_DECOR + 2].motion, 0, -1, 0x50, 0, 7);
    PushShownMotionKeyframe(scene->categories[MAKERMATIC_CATEGORY_DECOR + 2].motion, 0xf, -1, 0, 0, 7);
    PushAnimationChangeKeyframe(scene->categories[MAKERMATIC_CATEGORY_DECOR + 3].motion, 0, -1);
    PushAnimationChangeKeyframe(scene->categories[MAKERMATIC_CATEGORY_DECOR + 3].motion, 0x51, 0xe0);

    DrawMakerLabelText(scene, &scene->categories[MAKERMATIC_CATEGORY_GAME], GetMessageString(gMessageBank, MAKERMATIC_MSG_GAME_LABEL));
    DrawMakerLabelText(scene, &scene->categories[MAKERMATIC_CATEGORY_COMIC], GetMessageString(gMessageBank, MAKERMATIC_MSG_COMIC_LABEL));
    DrawMakerLabelText(scene, &scene->categories[MAKERMATIC_CATEGORY_RECORD], GetMessageString(gMessageBank, MAKERMATIC_MSG_RECORD_LABEL));

    /* A kind the save does not allow yet: second animation, and probably
     * locked (bit 7 of the flags byte 0x20). */
    MakerMaticSaveFlags *save = (MakerMaticSaveFlags *)((u8 *)&gSaveManager + 0);
    SetEntryAnimation(&scene->categories[MAKERMATIC_CATEGORY_GAME], save->canMake[MAKERMATIC_KIND_GAME] == 0, 0);
    SetEntryAnimation(&scene->categories[MAKERMATIC_CATEGORY_RECORD], save->canMake[MAKERMATIC_KIND_RECORD] == 0, 0);
    SetEntryAnimation(&scene->categories[MAKERMATIC_CATEGORY_COMIC], save->canMake[MAKERMATIC_KIND_COMIC] == 0, 0);
    MENU_CONTROL_BITS(&scene->categories[MAKERMATIC_CATEGORY_GAME])->locked = save->canMake[MAKERMATIC_KIND_GAME] == 0;
    MENU_CONTROL_BITS(&scene->categories[MAKERMATIC_CATEGORY_RECORD])->locked = save->canMake[MAKERMATIC_KIND_RECORD] == 0;
    MENU_CONTROL_BITS(&scene->categories[MAKERMATIC_CATEGORY_COMIC])->locked = save->canMake[MAKERMATIC_KIND_COMIC] == 0;

    for (s32 i = 0; i < MAKERMATIC_COMIC_PANELS; i++)
        InitCanvasSurface(&scene->comicPanels[i], MAKERMATIC_PANEL_WIDTH / 8, MAKERMATIC_PANEL_HEIGHT / 8);
    OpenCategorySelectionScreen(scene);
}
