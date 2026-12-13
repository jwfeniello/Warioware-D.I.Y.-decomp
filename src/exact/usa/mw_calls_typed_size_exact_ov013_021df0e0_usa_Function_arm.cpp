/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitPreviewSceneDisplay ov013_021df0e0_usa_Function
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetControlVisibility target_0200ea20
#define gBgLayers target_021a0ad0
#define LoadBgPaletteSlot target_020085c0
#define gScreens target_020c94f4
#define SetSpriteAnimationIndex target_0200aa2c
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define gEditLock target_021a2c24
#define SetEntryAnimation target_02011960
#define gMessageBank target_021a2760
#define LoadMessageBank target_0200c2e0
#define LoadTwoResources target_0200136c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define LoadCharacterGraphicsFile target_020088e0
#define LoadSceneCharResource target_0200aff0
#define SetSpriteAnimParams target_020118bc
#define DrawPatternThumbnail target_02039a64
#define gSaveManagerHigh target_021cad24
#define gNoCallback target_020bfc00
#define ReleaseSceneResources_021dffd4 target_021dffd4
#define InitializeScenePromptControls target_02035678
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define ResetBackgroundLayers target_02009b20
#define SetSceneLayerParams target_02008ddc
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define LoadCanvasCharFileWithFormat target_01ff8540
#define AttachSpriteWidgetWithCallbacks target_02011ddc
#define AttachSpriteWidgetToVector target_020114b0
#define SetWidgetHandler target_02011dbc
#define CheckScriptSceneReady target_02046d6c
#define InitSceneScriptControls target_02039d9c
#define HideControlAndRefresh target_02045e50
#define SetUpEventProcSprite target_02046ca8
#define GetMessageString target_0200c3cc
#define InitSceneMessageWindow target_02038de4
#define SelectNodeEntry target_02011cc8
#define IsRecordSongBlank target_021e2044
#define IsRecordPatternUsed target_021dff98
#define StartSlideInFromLeft target_0200f3b4
#define DrawRecordTitle target_021e1df0
#define ShowRecordSongLength target_021e1f64
#define ShowRecordPlaybackTime target_021e1e60
#define ApplyRecordEditLock target_021e1684
#define InitTempoTiming target_020346e8
#define CheckFileExistsWhenIdle target_0200604c
#define IsSceneEnabled target_02039dbc
#define StartScreenFadeOnce target_02005f30
#define ShowControlWithParams target_02012198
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
void LoadTwoResources(void *a);
int GetSpriteShapeSizeIndex(int a);
void LoadSceneResourceDefault(void *a, void *b, int c);
void LoadCharacterGraphicsFile(int a, void *b, int c, int d);
void LoadSceneCharResource(int a, void *b, int c, int d);
void ResetBackgroundLayers(void *a);
void SetSceneLayerParams(void *a, int b, int c);
void FillTilemapRange(void *a, int b);
void LoadScreenTilemap(void *a, void *b, int c, int d);
int LoadAndRegisterPaletteFile(void *a, void *b, int c);
int LoadAndRegisterTextureFile(void *a, void *b, int c);
void LoadCanvasCharFileWithFormat(void *a, void *b, int c, int d);
void LoadBgPaletteSlot(int a, int b);
void AttachSpriteWidgetWithCallbacks(void *a, void *b, void *c, int d, void *e, int f, int g, int h);
void AttachSpriteWidgetToVector(void *a, void *b, void *c, int d, void *e, int f, int g, int h);
/* A callback passed by value, as its two words. */
struct Vec2 { int x, y; };
/* A callback copied as two words (a struct with an array: loads both
 * words before storing them). */
struct CallbackWords { u32 words[2]; };
void SetWidgetHandler(void *a, void *b, Vec2 v);
int AttachChildToVector_02010eb0(void *a, void *b);
int CheckScriptSceneReady(void *a);
void InitSceneScriptControls(RecordHome *home);
void HideControlAndRefresh(void *a);
void SetSpriteAnimParams(void *a, int b, int c, int d);
void SetControlVisibility(void *a, int b);
void SetUpEventProcSprite(void *a, int b, int c, int d, int e);
int GetMessageString(void *a, int b);
void InitSceneMessageWindow(RecordHome *home, int b);
void SelectNodeEntry(void *a, int b);
int IsRecordSongBlank(RecordHome *home);
void SetSpriteAnimationIndex(void *a, int b);
int DrawPatternThumbnail(RecordHome *home, void *b, void *c, int d);
int IsRecordPatternUsed(void *a, int b);
void SetEntryAnimation(void *a, int b, int c);
void StartSlideInFromLeft(void *a, int b, int c, void *d, Vec2 v);
void DrawRecordTitle(RecordHome *home);
void ShowRecordSongLength(RecordHome *home);
void ShowRecordPlaybackTime(RecordHome *home);
void ApplyRecordEditLock(RecordHome *home);
void InitTempoTiming(void *a, int b);
void CheckFileExistsWhenIdle(void *a, int b);
int IsSceneEnabled(void);
void StartScreenFadeOnce(void *a, int b);
void ShowControlWithParams(void *a, int b, int c, int d, int e);

extern u8 gMessageBank[];
extern s32 gEditLock;
/* File names (Menu/RTH and Menu/Misc). */
extern u8 target_021e4224[];   /* "Menu/RTH" */
extern u8 target_021e4230[];   /* "RTHB.NCLR" */
extern u8 target_021e423c[];   /* "RTHO.NCLR" */
extern u8 target_021e4248[];   /* "RTHB.NCGR.P" */
extern u8 target_021e4254[];   /* "RTHO.NCGR.P" */
extern u8 target_021e4260[];   /* "RTHB0.NSCR" */
extern u8 target_021e426c[];   /* "RTHB2.NSCR" */
extern u8 target_021e4278[];   /* "RTHO.NCER" */
extern u8 target_021e4284[];   /* "RTHO.NANR" */
extern u8 target_021e4290[];   /* "Menu/Misc" */
extern u8 target_021e429c[];   /* "MBaseBWindow0.NCGR" */
extern u8 target_021e42b0[];   /* "MBaseWindow1.NSCR" */
extern u8 target_021e42c4[];   /* "MBaseWindow2.NSCR" */
/* The page background files: gRecordHomeHandlers[HOME_PAGE_BACKGROUND_FILES]. */
extern void *target_021e3460[];
extern BgLayer target_021a0b0c;  /* gBgLayers[3], main BG3 */
/* Layout tables of the sprite arrays (ArrangementLayout records of
 * wwdiy/music_editor.h, 0x40 bytes each). */
extern u8 target_021e21ac[];   /* pageTabs */
extern u8 target_021e3a64[];   /* menuButtons */
extern u8 target_021e3b64[];   /* bars */
extern u8 target_021e3664[];   /* titleSprites */
extern u8 target_021e35e4[];   /* makeButton */
extern u8 target_021e36e4[];   /* editButtons */
extern u8 target_021e3624[];   /* nameButton */
extern u8 target_021e23ac[];   /* topSprites */
extern u8 target_021e25ac[];   /* patternSprites */
extern u8 target_021e222c[];   /* timeDigits */
extern SceneCallback gRecordHomeHandlers[];
extern u8 target_021e216c[];   /* scriptSprite's layout */
extern RecordFile *gSaveWriteRecord;
extern SaveManagerHigh gSaveManagerHigh;
extern Vec2 gNoCallback;
/* Set: the menu music is not started (ExitSceneAndClearFlag_021ded18). */
extern u8 target_021a2b5e;
/* Probably the menu music player. */
extern u8 target_020ca010[];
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

#define LOAD_BG_PALETTE(target) LoadSceneResourceDefault(&gPalettes[GetSpriteShapeSizeIndex(target)], \
    target_021e4230, 0)
#define LOAD_OBJ_PALETTE(target) LoadSceneResourceDefault(&gPalettes[GetSpriteShapeSizeIndex(target)], \
    target_021e423c, 0)

/* Attaches a sprite array to its list with its layout table. */
#define ATTACH_SPRITES(list, array, layouts, count) \
    AttachSpriteWidgetToVector(&home->list, array, layouts, count, RECEIVER(home), \
        home->sprites.palette, home->sprites.characters, 0)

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
    LoadTwoResources(target_021e4224);

    LOAD_BG_PALETTE(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG);
    LOAD_BG_PALETTE(GRAPHICS_SUB_ENGINE | GRAPHICS_BG);
    LOAD_OBJ_PALETTE(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ);
    LOAD_OBJ_PALETTE(GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ);
    LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, target_021e4248, 0, 1);
    LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, target_021e4248, 0, 1);
    LoadSceneCharResource(GRAPHICS_MAIN_ENGINE, target_021e4254, 0, 1);
    LoadSceneCharResource(GRAPHICS_SUB_ENGINE, target_021e4254, 0, 1);

    ResetBackgroundLayers(gBgLayers);
    SetSceneLayerParams(&gSubBg1, 3, 0);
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
    LoadScreenTilemap(gBgLayers, target_021e4260, 0, 0);
    LoadScreenTilemap(&gSubBg0, target_021e426c, 0, 0);
    gBgLayers[0].visible = 1;
    gBgLayers[4].visible = 1;

    for (int page = 0; page < RECORD_HOME_PAGES; page++)
        LoadScreenTilemap(home->pageBackgrounds[page], target_021e3460[page], 0, 0);

    home->sprites.files[0] = (void *)LoadAndRegisterPaletteFile(&home->sprites.palette, target_021e4278, 0);
    home->sprites.files[1] = (void *)LoadAndRegisterTextureFile(&home->sprites.characters, target_021e4284, 0);
    LoadTwoResources(target_021e4290);
    LoadCanvasCharFileWithFormat(&home->windowImage, target_021e429c, 0, 0);
    LoadScreenTilemap(home->windowFrame, target_021e42b0, 0, 0);
    LoadScreenTilemap(home->windowFrameAlt, target_021e42c4, 0, 0);

    LoadBgPaletteSlot(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 0, 0);
    LoadBgPaletteSlot(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 1, 0);
    LoadBgPaletteSlot(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2, 0);
    LoadBgPaletteSlot(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3, 0);
    LoadBgPaletteSlot(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 0, 0);
    LoadBgPaletteSlot(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1, 0);
    LoadBgPaletteSlot(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2, 0);
    LoadBgPaletteSlot(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, 0);
    LoadBgPaletteSlot(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, 1);

    AttachSpriteWidgetWithCallbacks(&home->pageTabGroup, home->pageTabs, target_021e21ac, RECORD_HOME_PAGES,
                                    RECEIVER(home), home->sprites.palette, home->sprites.characters, 0);
    ATTACH_SPRITES(menuList, home->menuButtons, target_021e3a64, RECORD_HOME_MENU_BUTTONS);
    ATTACH_SPRITES(barList, home->bars, target_021e3b64, RECORD_HOME_BARS);
    ATTACH_SPRITES(titleList, home->titleSprites, target_021e3664, 2);
    ATTACH_SPRITES(makeList, &home->makeButton, target_021e35e4, 1);
    ATTACH_SPRITES(editList, home->editButtons, target_021e36e4, 2);
    ATTACH_SPRITES(nameList, &home->nameButton, target_021e3624, 1);
    ATTACH_SPRITES(topList, home->topSprites, target_021e23ac, RECORD_HOME_TOP_SPRITES);
    ATTACH_SPRITES(patternList, home->patternSprites, target_021e25ac, RECORD_HOME_PATTERN_SPRITES);
    ATTACH_SPRITES(timeList, home->timeDigits, target_021e222c, RECORD_HOME_TIME_DIGITS);

    {
        Vec2 handler;
        handler.x = gRecordHomeHandlers[HOME_HANDLER_PAGE_TAB].function;
        handler.y = gRecordHomeHandlers[HOME_HANDLER_PAGE_TAB].adjust - SCENE_CALLBACK_ADJUST;
        Vec2 *handlerPointer = &handler;
        SetWidgetHandler(&home->pageTabGroup, RECEIVER(home), *handlerPointer);
    }

    AttachChildToVector_02010eb0(&home->base.control, &home->pageTabGroup);
    AttachChildToVector_02010eb0(&home->base.control, &home->menuList);
    AttachChildToVector_02010eb0(&home->base.control, &home->barList);
    AttachChildToVector_02010eb0(&home->base.control, &home->titleList);
    AttachChildToVector_02010eb0(&home->base.control, &home->makeList);
    AttachChildToVector_02010eb0(&home->base.control, &home->editList);
    AttachChildToVector_02010eb0(&home->base.control, &home->nameList);
    AttachChildToVector_02010eb0(&home->base.control, &home->patternList);
    AttachChildToVector_02010eb0(&home->base.control, &home->topList);
    AttachChildToVector_02010eb0(&home->base.control, &home->timeList);
    AttachChildToVector_02010eb0(&home->base.control, &home->savingWindow);
    AttachChildToVector_02010eb0(&home->base.control, &home->keyboard);
    AttachChildToVector_02010eb0(&home->base.control, home->base.widgets);
    AttachChildToVector_02010eb0(&home->base.control, &home->base.promptList);
    AttachChildToVector_02010eb0(&home->base.control, &home->scriptSprite);
    AttachChildToVector_02010eb0(&home->base.control, home->base.panel);
    AttachChildToVector_02010eb0(&home->base.control, &home->scriptText);
    AttachChildToVector_02010eb0(&home->base.control, &home->fade);
    AttachChildToVector_02010eb0(&home->base.control, &home->script);

    if (CheckScriptSceneReady(&home->script)) {
        RecordHomeSprite *sprite;
        InitSceneScriptControls(home);
        HideControlAndRefresh(&home->scriptText);
        home->scriptText.receiver = RECEIVER(home);
        SetSpriteAnimParams(&home->scriptSprite, home->sprites.palette, home->sprites.characters, 0);
        sprite = &home->scriptSprite;
        /* Virtual slot 14 (vtable + 0x38), given a layout table and the
         * receiver; probably attaches the sprite to its layout. */
        (*(void (**)(void *, void *, void *))(*(u8 **)sprite + 0x38))(sprite, target_021e216c, RECEIVER(home));
        SetControlVisibility(&home->scriptSprite, 0);
        home->scriptSprite.unknown18 = 1;
        SetUpEventProcSprite(&home->script, home->sprites.palette, home->sprites.characters, 0, 0xc4);
        home->script.receiver = RECEIVER(home);
        home->script.fade = &home->fade;
        home->script.panel = home->base.panel;
        home->script.sprite = &home->scriptSprite;
        home->script.text = &home->scriptText;
        home->script.promptList = &home->base.promptList;
        home->script.windowFrame = home->windowFrame;
        home->script.unknownD8 = 0x200;
    }

    InitSceneMessageWindow(home, GetMessageString(gMessageBank, RECORD_HOME_MSG_SONG_HELP));
    RECORD_HOME_HELP(home)->changed = 1;
    SetControlVisibility(&home->barList, 1);
    SetControlVisibility(&home->titleList, 0);
    home->keyboard.list.receiver = RECEIVER(home);
    SetControlVisibility(&home->keyboard, 0);
    SelectNodeEntry(&home->pageTabGroup, (s16)home->page);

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

    SetSpriteAnimParams(&home->savingWindow, home->sprites.palette, home->sprites.characters, 0);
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
    StartSlideInFromLeft(&home->topSprites[HOME_TOP_HEADER], 0x48, 8, RECEIVER(home), gNoCallback);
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
        CheckFileExistsWhenIdle(target_020ca010, 0x17);
        if (IsSceneEnabled())
            StartScreenFadeOnce(target_020ca010, 0x162);
    }
    if (gEditLock == RECORD_HOME_EDIT_3) {
        SetControlVisibility(&home->topSprites[HOME_TOP_HEADER], 0);
        gScreens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG1;
    }
    ShowControlWithParams(&home->fade, RECORD_HOME_FADE_IN, RECORD_HOME_FADE_FRAMES, 1, 1);
    *(CallbackWords *)&home->fade.done = *(CallbackWords *)&gNoCallback;
}
