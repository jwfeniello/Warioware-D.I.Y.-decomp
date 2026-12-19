/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitPreviewSceneDisplay ov013_021df0e0_usa_Function
#define AddDisplayChild target_02010eb0
#define SetControlVisibility target_0200ea20
#define gBgLayers target_021a0ad0
#define ClearVramTile target_020085c0
#define gScreens target_020c94f4
#define SetSpriteAnimationIndex target_0200aa2c
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define gEditLock target_021a2c24
#define SetEntryAnimation target_02011960
#define gMessageBank target_021a2760
#define LoadMessageBank target_0200c2e0
#define SetRomDirectory target_0200136c
#define GetPaletteIndexForTarget target_02007eb0
#define LoadPaletteFile target_02007a58
#define LoadCharacterGraphicsFile target_020088e0
#define LoadObjCharFile target_0200aff0
#define SetSpriteAnimParams target_020118bc
#define DrawPatternThumbnail target_02039a64
#define str_RTHB_NCGR_P target_021e4248
#define str_RTHO_NCGR_P target_021e4254
#define gSaveManagerHigh target_021cad24
#define gNoCallback target_020bfc00
#define gSound target_020ca010
#define ReleaseSceneResources_021dffd4 target_021dffd4
#define InitializeScenePromptControls target_02035678
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define ResetBackgroundLayers target_02009b20
#define SetTilemapFormatAndSize target_02008ddc
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define LoadCanvasCharFileWithFormat target_01ff8540
#define AddRadioButtonArray target_02011ddc
#define AttachSpriteWidgetToVector target_020114b0
#define SetRadioChangeHandler target_02011dbc
#define ResumeTutorialScript target_02046d6c
#define SetUpSceneBalloon target_02039d9c
#define HideMask target_02045e50
#define SetUpEventProcSprite target_02046ca8
#define GetMessageString target_0200c3cc
#define StartSceneHelpText target_02038de4
#define SelectRadioButton target_02011cc8
#define IsRecordSongBlank target_021e2044
#define IsRecordPatternUsed target_021dff98
#define MoveLeftThen target_0200f3b4
#define DrawRecordTitle target_021e1df0
#define ShowRecordSongLength target_021e1f64
#define ShowRecordPlaybackTime target_021e1e60
#define ApplyRecordEditLock target_021e1684
#define InitTempoTiming target_020346e8
#define LoadScreenSoundGroup target_0200604c
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define PlayMusicOnce target_02005f30
#define StartDisplayFade target_02012198
#define gRecordHomeFolder target_021e4224
#define str_RTHB_NCLR target_021e4230
#define str_RTHO_NCLR target_021e423c
#define gRecordHomeScreenFile target_021e4260
#define str_RTHB2_NSCR target_021e426c
#define str_RTHO_NCER target_021e4278
#define str_RTHO_NANR target_021e4284
#define str_Menu_Misc_ov013 target_021e4290
#define str_MBaseBWindow0_NCGR_ov013 target_021e429c
#define str_MBaseWindow1_NSCR_ov013 target_021e42b0
#define str_MBaseWindow2_NSCR_ov013 target_021e42c4
#define InitPreviewSceneDisplay_data_021e3460 target_021e3460
#define InitPreviewSceneDisplay_data_021e21ac target_021e21ac
#define InitPreviewSceneDisplay_data_021e23ac target_021e23ac
#define InitPreviewSceneDisplay_data_021e25ac target_021e25ac
#define InitPreviewSceneDisplay_data_021e222c target_021e222c
#define InitPreviewSceneDisplay_data_021e216c target_021e216c
#define gPalettes target_021a0a6c
#define gSubBg1 target_021a0b34
#define gMainBg1 target_021a0ae4
/* NAMES END */
#pragma always_inline on
#include "wwdiy/record_home.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
void ReleaseSceneResources_021dffd4(RecordHome *home);
void InitializeScenePromptControls(RecordHome *home);
void LoadMessageBank(void *a, int b);
void ResetScreenSettings(void *a);
void ApplyDisplaySettings(void *a);
void SetRomDirectory(void *a);
int GetPaletteIndexForTarget(int a);
void LoadPaletteFile(void *a, void *b, int c);
void LoadCharacterGraphicsFile(int a, void *b, int c, int d);
void LoadObjCharFile(int a, void *b, int c, int d);
void ResetBackgroundLayers(void *a);
void SetTilemapFormatAndSize(void *a, int b, int c);
void FillTilemapRange(void *a, int b);
void LoadScreenTilemap(void *a, void *b, int c, int d);
int LoadCellBankFile(void *a, void *b, int c);
int LoadAnimationBankFile(void *a, void *b, int c);
void LoadCanvasCharFileWithFormat(void *a, void *b, int c, int d);
void ClearVramTile(int a, int b);
void AddRadioButtonArray(void *a, void *b, void *c, int d, void *e, int f, int g, int h);
void AttachSpriteWidgetToVector(void *a, void *b, void *c, int d, void *e, int f, int g, int h);
/* A callback passed by value, as its two words. */
struct Vec2 { int x, y; };
/* A callback copied as two words (a struct with an array: loads both
 * words before storing them). */
struct CallbackWords { u32 words[2]; };
void SetRadioChangeHandler(void *a, void *b, Vec2 v);
int AddDisplayChild(void *a, void *b);
int ResumeTutorialScript(void *a);
void SetUpSceneBalloon(RecordHome *home);
void HideMask(void *a);
void SetSpriteAnimParams(void *a, int b, int c, int d);
void SetControlVisibility(void *a, int b);
void SetUpEventProcSprite(void *a, int b, int c, int d, int e);
int GetMessageString(void *a, int b);
void StartSceneHelpText(RecordHome *home, int b);
void SelectRadioButton(void *a, int b);
int IsRecordSongBlank(RecordHome *home);
void SetSpriteAnimationIndex(void *a, int b);
int DrawPatternThumbnail(RecordHome *home, void *b, void *c, int d);
int IsRecordPatternUsed(void *a, int b);
void SetEntryAnimation(void *a, int b, int c);
void MoveLeftThen(void *a, int b, int c, void *d, Vec2 v);
void DrawRecordTitle(RecordHome *home);
void ShowRecordSongLength(RecordHome *home);
void ShowRecordPlaybackTime(RecordHome *home);
void ApplyRecordEditLock(RecordHome *home);
void InitTempoTiming(void *a, int b);
void LoadScreenSoundGroup(void *a, int b);
int IsSaveFlag2ClearOrEditLocked(void);
void PlayMusicOnce(void *a, int b);
void StartDisplayFade(void *a, int b, int c, int d, int e);

extern u8 gMessageBank[];
extern s32 gEditLock;
/* File names (Menu/RTH and Menu/Misc). */
extern u8 gRecordHomeFolder[];   /* "Menu/RTH" */
extern u8 str_RTHB_NCLR[];   /* "RTHB.NCLR" */
extern u8 str_RTHO_NCLR[];   /* "RTHO.NCLR" */
extern u8 str_RTHB_NCGR_P[];   /* "RTHB.NCGR.P" */
extern u8 str_RTHO_NCGR_P[];   /* "RTHO.NCGR.P" */
extern u8 gRecordHomeScreenFile[];   /* "RTHB0.NSCR" */
extern u8 str_RTHB2_NSCR[];   /* "RTHB2.NSCR" */
extern u8 str_RTHO_NCER[];   /* "RTHO.NCER" */
extern u8 str_RTHO_NANR[];   /* "RTHO.NANR" */
extern u8 str_Menu_Misc_ov013[];   /* "Menu/Misc" */
extern u8 str_MBaseBWindow0_NCGR_ov013[];   /* "MBaseBWindow0.NCGR" */
extern u8 str_MBaseWindow1_NSCR_ov013[];   /* "MBaseWindow1.NSCR" */
extern u8 str_MBaseWindow2_NSCR_ov013[];   /* "MBaseWindow2.NSCR" */
/* The page background files: gRecordHomeHandlers[HOME_PAGE_BACKGROUND_FILES]. */
extern void *InitPreviewSceneDisplay_data_021e3460[];
extern BgLayer target_021a0b0c;  /* gBgLayers[3], main BG3 */
/* Layout tables of the sprite arrays (ArrangementLayout records of
 * wwdiy/music_editor.h, 0x40 bytes each). */
extern u8 InitPreviewSceneDisplay_data_021e21ac[];   /* pageTabs */
extern u8 target_021e3a64[];   /* menuButtons */
extern u8 target_021e3b64[];   /* bars */
extern u8 target_021e3664[];   /* titleSprites */
extern u8 target_021e35e4[];   /* makeButton */
extern u8 target_021e36e4[];   /* editButtons */
extern u8 target_021e3624[];   /* nameButton */
extern u8 InitPreviewSceneDisplay_data_021e23ac[];   /* topSprites */
extern u8 InitPreviewSceneDisplay_data_021e25ac[];   /* patternSprites */
extern u8 InitPreviewSceneDisplay_data_021e222c[];   /* timeDigits */
extern SceneCallback gRecordHomeHandlers[];
extern u8 InitPreviewSceneDisplay_data_021e216c[];   /* scriptSprite's layout */
extern RecordFile *gSaveWriteRecord;
extern SaveManagerHigh gSaveManagerHigh;
extern Vec2 gNoCallback;
/* Set: the menu music is not started (ExitSceneAndClearFlag_021ded18). */
extern u8 target_021a2b5e;
/* Probably the menu music player. */
extern u8 gSound[];
}

/* The scene's control as the callbacks' receiver. The C++ conversion to
 * the base class at 0x38 includes a null test; &home->base.control
 * compiles differently. */
struct SceneHead { u8 pad[0x38]; };
struct SceneControlBase { int dummy; };
struct SceneClass : SceneHead, SceneControlBase {};
#define RECEIVER(home) ((u8 *)static_cast<SceneControlBase *>((SceneClass *)(home)))

/* A word of gScreens[screen] that wwdiy/scene.h does not name. */
#define SCREEN_WORD(screen, offset) (*(s32 *)((u8 *)&gScreens[screen] + (offset)))
#define SCREEN_LAYER_BG1 0x02

/* A word of the save manager that SaveManagerHigh does not name, read
 * through gSaveManagerHigh. */
#define SAVE_MANAGER_WORD(offset) (*(s32 *)((u8 *)&gSaveManagerHigh + (offset) - SAVE_MANAGER_HIGH))

#define LOAD_BG_PALETTE(target) LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(target)], \
    str_RTHB_NCLR, 0)
#define LOAD_OBJ_PALETTE(target) LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(target)], \
    str_RTHO_NCLR, 0)

/* Attaches a sprite array to its list with its layout table. */
#define ATTACH_SPRITES(list, array, layouts, count) \
    AttachSpriteWidgetToVector(&home->list, array, layouts, count, RECEIVER(home), \
        home->sprites.cells, home->sprites.animations, 0)

/* Sets the screen up: releases what a previous setup loaded, loads the
 * message banks, the display settings, palettes, characters, tilemaps
 * and the sprite files of Menu/RTH, attaches every sprite array to its
 * list and every list to the scene's control, sets up the lesson script if
 * one runs, then shows the song: the page tabs, the Make or Make/Delete
 * buttons, the pattern thumbnails and bars, the goal flag, tempo, option,
 * title, length and time, the controls of the edit lock, and starts the
 * menu music and the fade in. */
extern "C" void InitPreviewSceneDisplay(RecordHome *home)
{
    ReleaseSceneResources_021dffd4(home);
    InitializeScenePromptControls(home);
    LoadMessageBank(gMessageBank, RECORD_HOME_PROMPT_BANK);
    LoadMessageBank(gMessageBank, RECORD_HOME_HELP_BANK);
    ResetScreenSettings(gScreens);

    SCREEN_WORD(SCREEN_SUB, 0x08) = 0;
    gScreens[SCREEN_SUB].unknown60 = 1;
    SCREEN_WORD(SCREEN_SUB, 0x24) = 1;
    SCREEN_WORD(SCREEN_SUB, 0x30) = 4;
    SCREEN_WORD(SCREEN_SUB, 0x68) = 1;
    gScreens[SCREEN_MAIN].layers = SCREEN_LAYER_BG0 | SCREEN_LAYER_BG1 | SCREEN_LAYER_BG2 | SCREEN_LAYER_OBJ;
    gScreens[SCREEN_SUB].layers = SCREEN_LAYER_BG0 | SCREEN_LAYER_BG1 | SCREEN_LAYER_OBJ;
    if (gEditLock == RECORD_HOME_EDIT_READ_ONLY)
        gScreens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG1;
    ApplyDisplaySettings(gScreens);
    SetRomDirectory(gRecordHomeFolder);

    LOAD_BG_PALETTE(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG);
    LOAD_BG_PALETTE(GRAPHICS_SUB_ENGINE | GRAPHICS_BG);
    LOAD_OBJ_PALETTE(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ);
    LOAD_OBJ_PALETTE(GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ);
    LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, str_RTHB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_RTHB_NCGR_P, 0, 1);
    LoadObjCharFile(GRAPHICS_MAIN_ENGINE, str_RTHO_NCGR_P, 0, 1);
    LoadObjCharFile(GRAPHICS_SUB_ENGINE, str_RTHO_NCGR_P, 0, 1);

    ResetBackgroundLayers(gBgLayers);
    SetTilemapFormatAndSize(&gSubBg1, 3, 0);
    gBgLayers[0].visible = 1;
    gBgLayers[1].visible = 1;
    gBgLayers[2].visible = 1;
    gBgLayers[3].visible = 1;
    gBgLayers[4].visible = 1;
    gBgLayers[5].visible = 1;
    gBgLayers[6].visible = 1;
    gBgLayers[7].visible = 1;
    FillTilemapRange(&gMainBg1, 0);
    FillTilemapRange(&gMainBg2, 0);
    FillTilemapRange(&target_021a0b0c, 0);
    FillTilemapRange(&gSubBg0, 0);
    FillTilemapRange(&gSubBg1, 0);
    FillTilemapRange(&gSubBg2, 0);
    LoadScreenTilemap(gBgLayers, gRecordHomeScreenFile, 0, 0);
    LoadScreenTilemap(&gSubBg0, str_RTHB2_NSCR, 0, 0);
    gBgLayers[0].visible = 1;
    gBgLayers[4].visible = 1;

    for (int page = 0; page < RECORD_HOME_PAGES; page++)
        LoadScreenTilemap(home->pageBackgrounds[page], InitPreviewSceneDisplay_data_021e3460[page], 0, 0);

    home->sprites.files[0] = (void *)LoadCellBankFile(&home->sprites.cells, str_RTHO_NCER, 0);
    home->sprites.files[1] = (void *)LoadAnimationBankFile(&home->sprites.animations, str_RTHO_NANR, 0);
    SetRomDirectory(str_Menu_Misc_ov013);
    LoadCanvasCharFileWithFormat(&home->windowImage, str_MBaseBWindow0_NCGR_ov013, 0, 0);
    LoadScreenTilemap(home->windowFrame, str_MBaseWindow1_NSCR_ov013, 0, 0);
    LoadScreenTilemap(home->windowFrameAlt, str_MBaseWindow2_NSCR_ov013, 0, 0);

    ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 0, 0);
    ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 1, 0);
    ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2, 0);
    ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3, 0);
    ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 0, 0);
    ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1, 0);
    ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2, 0);
    ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, 0);
    ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, 1);

    AddRadioButtonArray(&home->pageTabGroup, home->pageTabs, InitPreviewSceneDisplay_data_021e21ac, RECORD_HOME_PAGES,
                                    RECEIVER(home), home->sprites.cells, home->sprites.animations, 0);
    ATTACH_SPRITES(menuList, home->menuButtons, target_021e3a64, RECORD_HOME_MENU_BUTTONS);
    ATTACH_SPRITES(barList, home->bars, target_021e3b64, RECORD_HOME_BARS);
    ATTACH_SPRITES(titleList, home->titleSprites, target_021e3664, 2);
    ATTACH_SPRITES(makeList, &home->makeButton, target_021e35e4, 1);
    ATTACH_SPRITES(editList, home->editButtons, target_021e36e4, 2);
    ATTACH_SPRITES(nameList, &home->nameButton, target_021e3624, 1);
    ATTACH_SPRITES(topList, home->topSprites, InitPreviewSceneDisplay_data_021e23ac, RECORD_HOME_TOP_SPRITES);
    ATTACH_SPRITES(patternList, home->patternSprites, InitPreviewSceneDisplay_data_021e25ac, RECORD_HOME_PATTERN_SPRITES);
    ATTACH_SPRITES(timeList, home->timeDigits, InitPreviewSceneDisplay_data_021e222c, RECORD_HOME_TIME_DIGITS);

    {
        Vec2 handler;
        handler.x = gRecordHomeHandlers[HOME_HANDLER_PAGE_TAB].function;
        handler.y = gRecordHomeHandlers[HOME_HANDLER_PAGE_TAB].adjust - SCENE_CALLBACK_ADJUST;
        Vec2 *handlerPointer = &handler;
        SetRadioChangeHandler(&home->pageTabGroup, RECEIVER(home), *handlerPointer);
    }

    AddDisplayChild(&home->base.control, &home->pageTabGroup);
    AddDisplayChild(&home->base.control, &home->menuList);
    AddDisplayChild(&home->base.control, &home->barList);
    AddDisplayChild(&home->base.control, &home->titleList);
    AddDisplayChild(&home->base.control, &home->makeList);
    AddDisplayChild(&home->base.control, &home->editList);
    AddDisplayChild(&home->base.control, &home->nameList);
    AddDisplayChild(&home->base.control, &home->patternList);
    AddDisplayChild(&home->base.control, &home->topList);
    AddDisplayChild(&home->base.control, &home->timeList);
    AddDisplayChild(&home->base.control, &home->savingWindow);
    AddDisplayChild(&home->base.control, &home->keyboard);
    AddDisplayChild(&home->base.control, home->base.widgets);
    AddDisplayChild(&home->base.control, &home->base.promptList);
    AddDisplayChild(&home->base.control, &home->scriptSprite);
    AddDisplayChild(&home->base.control, home->base.panel);
    AddDisplayChild(&home->base.control, &home->scriptText);
    AddDisplayChild(&home->base.control, &home->fade);
    AddDisplayChild(&home->base.control, &home->script);

    if (ResumeTutorialScript(&home->script)) {
        RecordHomeSprite *sprite;
        SetUpSceneBalloon(home);
        HideMask(&home->scriptText);
        home->scriptText.receiver = RECEIVER(home);
        SetSpriteAnimParams(&home->scriptSprite, home->sprites.cells, home->sprites.animations, 0);
        sprite = &home->scriptSprite;
        /* Virtual slot 14 (vtable + 0x38), given a layout table and the
         * receiver; probably attaches the sprite to its layout. */
        (*(void (**)(void *, void *, void *))(*(u8 **)sprite + 0x38))(sprite, InitPreviewSceneDisplay_data_021e216c, RECEIVER(home));
        SetControlVisibility(&home->scriptSprite, 0);
        home->scriptSprite.unknown18 = 1;
        SetUpEventProcSprite(&home->script, home->sprites.cells, home->sprites.animations, 0, 0xc4);
        home->script.receiver = RECEIVER(home);
        home->script.fade = &home->fade;
        home->script.panel = home->base.panel;
        home->script.sprite = &home->scriptSprite;
        home->script.text = &home->scriptText;
        home->script.promptList = &home->base.promptList;
        home->script.windowFrame = home->windowFrame;
        home->script.unknownD8 = 0x200;
    }

    StartSceneHelpText(home, GetMessageString(gMessageBank, RECORD_HOME_MSG_SONG_HELP));
    RECORD_HOME_HELP(home)->changed = 1;
    SetControlVisibility(&home->barList, 1);
    SetControlVisibility(&home->titleList, 0);
    home->keyboard.list.receiver = RECEIVER(home);
    SetControlVisibility(&home->keyboard, 0);
    SelectRadioButton(&home->pageTabGroup, (s16)home->page);

    /* The tab of the page shown is drawn in front. The cast through void *
     * keeps the array address apart from the field offset; the plain
     * home->pageTabs[tab] compiles differently. */
    for (int tab = 0; tab < RECORD_HOME_PAGES; tab++) {
        ((RecordHomeTab *)(void *)home->pageTabs)[tab].sprite.objPriority = (u8)((tab != home->page) ? 1 : 0);
    }

    if (IsRecordSongBlank(home)) {
        SetControlVisibility(&home->makeList, 1);
        SetControlVisibility(&home->editList, 0);
    } else {
        SetControlVisibility(&home->makeList, 0);
        SetControlVisibility(&home->editList, 1);
    }
    SetControlVisibility(&home->nameList, 0);

    SetSpriteAnimParams(&home->savingWindow, home->sprites.cells, home->sprites.animations, 0);
    home->savingWindow.sprite.x = 0x80;
    home->savingWindow.sprite.y = 0x6c;
    home->savingWindow.sprite.receiver = RECEIVER(home);
    SetControlVisibility(&home->savingWindow, 0);
    home->fade.receiver = RECEIVER(home);
    home->fade.flag21 = 1;

    /* Thumbnails, last pattern first. DrawPatternThumbnail returns 0 for
     * an empty pattern marked blank: it shows the blank thumbnail, and its
     * bar the blank animation, or is hidden past the song's end. */
    int i;
    RecordHomeSprite *thumbnail;
    RecordFile **recordPointer = &gSaveWriteRecord;
    RecordFile *record;
    for (i = MUSIC_PATTERNS - 1; i >= 0; i--) {
        thumbnail = &home->patternSprites[i + HOME_PATTERN_THUMBNAILS];
        SetSpriteAnimationIndex(thumbnail->image, (s16)(i + HOME_THUMBNAIL_ANIMATION));
        if (DrawPatternThumbnail(home, &(*recordPointer)->song.patterns[i], thumbnail->image, 0) == 0) {
            SetSpriteAnimationIndex(thumbnail->image, HOME_THUMBNAIL_BLANK);
            record = (*recordPointer);
            if (i >= (u8)record->song.pattern_count) {
                SetControlVisibility(&home->bars[i], 0);
            } else if (IsRecordPatternUsed(&record->song, i) == 0) {
                if (i != 0) {
                    RecordHomeSprite *bar = &home->bars[i];
                    SetSpriteAnimationIndex(bar->image, HOME_BAR_BLANK);
                } else {
                    RecordHomeSprite *bar = &home->bars[i];
                    SetSpriteAnimationIndex(bar->image, HOME_BAR_BLANK_PLAYING);
                }
            }
        }
    }

    /* The goal flag stands after the last pattern's thumbnail. */
    if ((u8)(*recordPointer)->song.pattern_count != 0) {
        home->topSprites[HOME_TOP_GOAL].x =
            home->patternSprites[(u8)(*recordPointer)->song.pattern_count + HOME_PATTERN_THUMBNAILS - 1].x + 0xd;
        home->topSprites[HOME_TOP_GOAL].y =
            home->patternSprites[(u8)(*recordPointer)->song.pattern_count + HOME_PATTERN_THUMBNAILS - 1].y - 0x20;
    }
    SetSpriteAnimationIndex(home->patternSprites[HOME_PATTERN_TEMPO].image,
                            (s16)((u8)(*recordPointer)->song.tempo + HOME_TEMPO_ANIMATION));
    if ((u8)(*recordPointer)->song.option != 0) {
        SetSpriteAnimationIndex(home->patternSprites[HOME_PATTERN_OPTION].image, HOME_OPTION_ANIMATION);
        SetEntryAnimation(&home->topSprites[HOME_TOP_PLAYHEAD], 0, 3);
    } else {
        SetControlVisibility(&home->patternSprites[HOME_PATTERN_OPTION], 0);
    }

    if (gEditLock != RECORD_HOME_EDIT_3) {
        int entry;
        if (gEditLock != RECORD_HOME_EDIT_READ_ONLY)
            entry = SAVE_MANAGER_WORD(OFFSET_OF(SaveManager, pairSlot[SAVE_KIND_RECORD]));
        else
            entry = 2;
        SetEntryAnimation(&home->topSprites[HOME_TOP_3], 0, entry);
    } else {
        SetSpriteAnimationIndex(home->topSprites[HOME_TOP_3].image, 0x46);
    }
    home->topSprites[HOME_TOP_PLAYHEAD].priority = 1;
    MoveLeftThen(&home->topSprites[HOME_TOP_HEADER], 0x48, 8, RECEIVER(home), gNoCallback);
    DrawRecordTitle(home);
    ShowRecordSongLength(home);
    ShowRecordPlaybackTime(home);

    /* Thumbnails and bars past the song's end use palette 2. */
    for (int pattern = 0; pattern < MUSIC_PATTERNS; pattern++) {
        if (pattern >= (u8)(*recordPointer)->song.pattern_count) {
            RecordHomeSprite *thumb = &home->patternSprites[pattern + HOME_PATTERN_THUMBNAILS];
            RecordHomeSprite *bar = &home->bars[pattern];
            thumb->palette = 2;
            bar->palette = 2;
        } else {
            RecordHomeSprite *thumb = &home->patternSprites[pattern + HOME_PATTERN_THUMBNAILS];
            RecordHomeSprite *bar = &home->bars[pattern];
            thumb->palette = 0;
            bar->palette = 0;
        }
    }

    SetEntryAnimation(&home->topSprites[HOME_TOP_LOCK], 0, gEditLock);
    ApplyRecordEditLock(home);
    InitTempoTiming(&home->timing, 0);
    home->timing.option = (u8)(*recordPointer)->song.option;
    {
        int tempo = (u8)(*recordPointer)->song.tempo;
        /* The 0xFF test never holds for the unsigned read; kept as written. */
        home->timing.bpm = (tempo == -1) ? RECORD_DEFAULT_BPM : MUSIC_TEMPO_BPM(tempo);
    }

    if (target_021a2b5e == 0) {
        LoadScreenSoundGroup(gSound, 0x17);
        if (IsSaveFlag2ClearOrEditLocked())
            PlayMusicOnce(gSound, 0x162);
    }
    if (gEditLock == RECORD_HOME_EDIT_3) {
        SetControlVisibility(&home->topSprites[HOME_TOP_HEADER], 0);
        gScreens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG1;
    }
    StartDisplayFade(&home->fade, RECORD_HOME_FADE_IN, RECORD_HOME_FADE_FRAMES, 1, 1);
    *(CallbackWords *)&home->fade.done = *(CallbackWords *)&gNoCallback;
}
