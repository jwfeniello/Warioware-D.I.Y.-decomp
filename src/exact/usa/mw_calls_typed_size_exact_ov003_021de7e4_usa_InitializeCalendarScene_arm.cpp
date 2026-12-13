/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpStudioScene ov003_021de7e4_usa_InitializeCalendarScene
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
#define gSaveManager target_021a2d24
#define AttachChildToVector_02010eb0 target_02010eb0
#define LoadScreenTilemap target_02009380
#define SetEntryAnimation target_02011960
#define LoadTwoResources target_0200136c
#define LoadCharacterGraphicsFile target_020088e0
#define LoadSceneCharResource target_0200aff0
#define FreeHeapLocked target_0200274c
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimationIndex target_0200aa2c
#define gSaveManagerHigh target_021cad24
#define gNoCallback target_020bfc00
#define ShutdownStudioScene target_021def6c
#define InitializeScenePromptControls target_02035678
#define LoadMessageBank target_0200c2e0
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define ResetBackgroundLayers target_02009b20
#define ReloadBackgroundPalettes target_02009b8c
#define FillTilemapRange target_02008e20
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define InitSceneFadeAnimation target_02039948
#define HideControlAndRefresh target_02045e50
#define ShowControlWithParams target_02012198
#define CallLoadCanvasTextScreen target_02043688
#define OpenMessageWindow target_02043aa0
#define OpenLessonFirstMessage target_021defdc
#define ShowStudioOptionMessage target_021df3c0
#define CommitSaveWithWorkerSync target_0202c25c
#define GetLatestDate target_0202d3c4
#define GetDateTimeFields target_0200131c
#define CheckFileExistsWhenIdle target_0200604c
#define StartScreenFadeOnce target_02005f30
#define gMessageBank target_021a2760
#define gPalettes target_021a0a6c
/* NAMES END */
#include "wwdiy/diy_studio.h"
#include "wwdiy/save.h"
typedef signed short s16;
typedef unsigned int u32;

extern "C" {
void ShutdownStudioScene(DiyStudio *studio);
void InitializeScenePromptControls(DiyStudio *studio);
void LoadMessageBank(u8 *bank, int index);
void ResetScreenSettings(ScreenSettings *screens);
void ApplyDisplaySettings(ScreenSettings *screens);
void LoadTwoResources(u8 *resources);
int GetSpriteShapeSizeIndex(int target);
void LoadSceneResourceDefault(PaletteBuffer *palette, u8 *file, int v);
void LoadCharacterGraphicsFile(int target, u8 *file, int b, int c);
void LoadSceneCharResource(int target, u8 *file, int b, int c);
void ResetBackgroundLayers(BgLayer *layers);
void ReloadBackgroundPalettes(BgLayer *layers);
void LoadScreenTilemap(BgLayer *layer, u8 *file, int a, int b);
void FillTilemapRange(BgLayer *layer, int v);
void FreeHeapLocked(void *block);
void *LoadAndRegisterPaletteFile(int *palette, u8 *file, int v);
void *LoadAndRegisterTextureFile(int *characters, u8 *file, int v);
void AttachSpriteWidgetToVector(SceneList *list, SceneSprite *sprites, u8 *layout, int count,
                                u8 *receiver, u32 palette, u32 characters, int z);
void InitSceneFadeAnimation(SceneSprite *sprite);
void SetControlVisibility(void *control, int visible);
void AttachChildToVector_02010eb0(SceneList *parent, void *child);
void HideControlAndRefresh(MenuMask *window);
void ShowControlWithParams(SceneFade *fade, int mode, int frames, int c, int d);
void CallLoadCanvasTextScreen(u8 *window);
void OpenMessageWindow(u8 *window, int v);
void SetEntryAnimation(SceneSprite *sprite, int a, int b);
void OpenLessonFirstMessage(DiyStudio *studio);
void ShowStudioOptionMessage(DiyStudio *studio);
void CommitSaveWithWorkerSync(SaveManager *save);
int GetLatestDate(void);
void GetDateTimeFields(int day, u32 *year, u32 *month, u32 *mday, u32 *wday);
void SetSpriteAnimationIndex(u8 *image, s16 animation);
void CheckFileExistsWhenIdle(u8 *sound, int v);
void StartScreenFadeOnce(u8 *sound, int v);

extern SaveManager gSaveManager;
extern SaveManagerHigh gSaveManagerHigh;
extern u8 gMessageBank[];
/* The files: data_ov003_021dffe8 (LoadTwoResources), 021dfff4 and 021e0004
 * (BG and OBJ palettes), 021e0010 and 021e0020 (BG characters), 021e0030
 * (OBJ characters), 021e0040 and 021e0050 (main BG0 tilemap with and
 * without the MakerMatic), 021e0068 (sub BG0 tilemap), 021e007c and
 * 021e0088 (the sprites' palette and texture). */
extern u8 target_021dffe8[], target_021dfff4[], target_021e0004[], target_021e0010[],
    target_021e0020[], target_021e0030[], target_021e0040[], target_021e0050[],
    target_021e0068[], target_021e007c[], target_021e0088[];
/* The layout records of the buttons (data_ov003_021dfda8, 64 bytes each,
 * x at +2 and y at +4, read through the symbols 021dfdaa and 021dfdac) and
 * of the info sprites (data_ov003_021df570). */
extern u8 target_021dfda8[], target_021dfdaa[], target_021dfdac[], target_021df570[];
extern const u32 gNoCallback[];
extern int gStudioSelection;
/* gSaveManager + 0x2000, a symbol of its own. */
extern u8 target_021a4d24[];
extern u8 target_020ca010[];
}
#define SAVE_FLAGS (*(u32 *)(target_021a4d24 + (OFFSET_OF(SaveRecord, flags) - 0x2000)))
#define LAYOUT_BYTES 64

/* The scene's control at 0x38 is its second base class: a static_cast to
 * it gives the receiver of the callbacks, as the retail code computes it. */
struct StudioBytes { u8 bytes[0x38]; };
struct StudioControlBase { u8 x; };
struct StudioClass : StudioBytes, StudioControlBase {};
#define RECEIVER(studio) ((u8 *)static_cast<StudioControlBase *>((StudioClass *)(studio)))
#define LOAD_PALETTE(target, file) \
    LoadSceneResourceDefault(gPalettes + GetSpriteShapeSizeIndex(target), file, 0)
#define SHOW_DIGIT(sprite, digit) \
    SetSpriteAnimationIndex(studio->infoSprites[sprite].image, (s16)((digit) + STUDIO_DIGIT_ANIMATION))

/* Sets up the D.I.Y. Studio: checks whether anything can be made yet,
 * loads the messages, palettes, characters and tilemaps of both screens,
 * attaches the buttons and info sprites, starts the fade-in, puts the
 * cursor on the selected option, shows the "finish Lesson 1" message on
 * the first locked visit (else the option's message), and draws today's
 * date on the calendar. */
extern "C" void SetUpStudioScene(DiyStudio *studio)
{
    int i;
    u32 year, month, mday, wday;

    studio->makingUnlocked = 1;
    if (gSaveManager.record.unknown06b6 == 0 && gSaveManager.record.unknown06b7 == 0 &&
        gSaveManager.record.unknown06b8 == 0)
        studio->makingUnlocked = 0;

    ShutdownStudioScene(studio);
    InitializeScenePromptControls(studio);
    LoadMessageBank(gMessageBank, STUDIO_MESSAGE_BANK);
    ResetScreenSettings(gScreens);
    gScreens[SCREEN_MAIN].layers = SCREEN_LAYER_BG0 | SCREEN_LAYER_OBJ;
    gScreens[SCREEN_SUB].layers = SCREEN_LAYER_BG0 | SCREEN_LAYER_BG2 | SCREEN_LAYER_OBJ;
    gScreens[SCREEN_SUB].unknown48 = 3;
    gScreens[SCREEN_SUB].unknown64 = 2;
    gScreens[SCREEN_SUB].unknown6C = 0;
    ApplyDisplaySettings(gScreens);
    LoadTwoResources(target_021dffe8);

    LOAD_PALETTE(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, target_021dfff4);
    LOAD_PALETTE(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, target_021dfff4);
    LOAD_PALETTE(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, target_021e0004);
    LOAD_PALETTE(GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, target_021e0004);
    LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, target_021e0010, 0, 1);
    LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, target_021e0020, 0, 1);
    LoadSceneCharResource(GRAPHICS_MAIN_ENGINE, target_021e0030, 0, 1);
    LoadSceneCharResource(GRAPHICS_SUB_ENGINE, target_021e0030, 0, 1);

    ResetBackgroundLayers(gBgLayers);
    ReloadBackgroundPalettes(gBgLayers);
    if (studio->makingUnlocked)
        LoadScreenTilemap(gBgLayers, target_021e0040, 0, 0);
    else
        LoadScreenTilemap(gBgLayers, target_021e0050, 0, 0);
    LoadScreenTilemap(&gSubBg0, target_021e0068, 0, 0);
    FillTilemapRange(&gSubBg2, 0);
    gBgLayers[0].visible = 1;
    gBgLayers[4].visible = 1;
    gBgLayers[6].visible = 1;

    if (studio->sprites.files[0]) {
        FreeHeapLocked(studio->sprites.files[0]);
        studio->sprites.files[0] = 0;
    }
    if (studio->sprites.files[1]) {
        FreeHeapLocked(studio->sprites.files[1]);
        studio->sprites.files[1] = 0;
    }
    studio->sprites.files[0] = LoadAndRegisterPaletteFile(&studio->sprites.palette, target_021e007c, 0);
    studio->sprites.files[1] = LoadAndRegisterTextureFile(&studio->sprites.characters, target_021e0088, 0);

    AttachSpriteWidgetToVector(&studio->buttonList, studio->buttons, target_021dfda8, STUDIO_BUTTONS,
                               RECEIVER(studio), studio->sprites.palette, studio->sprites.characters, 0);
    AttachSpriteWidgetToVector(&studio->infoList, studio->infoSprites, target_021df570,
                               STUDIO_INFO_SPRITES, RECEIVER(studio), studio->sprites.palette,
                               studio->sprites.characters, 0);

    studio->infoList.receiver = RECEIVER(studio);
    InitSceneFadeAnimation(&studio->infoSprites[STUDIO_INFO_FADE]);
    SetControlVisibility(&studio->infoSprites[STUDIO_INFO_TEXT_MORE], 0);
    AttachChildToVector_02010eb0(&studio->base.control, &studio->buttonList);
    AttachChildToVector_02010eb0(&studio->base.control, &studio->infoList);
    HideControlAndRefresh(&studio->speech);
    studio->speech.receiver = RECEIVER(studio);
    AttachChildToVector_02010eb0(&studio->base.control, &studio->speech);
    studio->fade.receiver = RECEIVER(studio);
    studio->fade.flag21 = 1;
    AttachChildToVector_02010eb0(&studio->base.control, &studio->fade);
    ShowControlWithParams(&studio->fade, SCENE_FADE_IN, 16, 1, 1);

    studio->fade.done.function = gNoCallback[0];
    studio->fade.done.adjust = gNoCallback[1];
    if (studio->makingUnlocked == 0)
        studio->base.messageWindow[STUDIO_TEXT_LOCKED_OFFSET] = 1;
    CallLoadCanvasTextScreen(studio->base.messageWindow);
    OpenMessageWindow(studio->base.messageWindow, 0x18);

    if (studio->makingUnlocked == 0) {
        /* Hide the MakerMatic; it cannot be selected. */
        SetControlVisibility(&studio->infoSprites[STUDIO_INFO_FADE], 0);
        SetControlVisibility(&studio->infoSprites[STUDIO_INFO_LOCKED_0], 0);
        SetControlVisibility(&studio->buttons[STUDIO_BUTTON_OPTION + STUDIO_OPTION_MAKERMATIC], 0);
        SetControlVisibility(&studio->buttons[STUDIO_BUTTON_HIGHLIGHT + STUDIO_OPTION_MAKERMATIC], 0);
        if (gStudioSelection == STUDIO_OPTION_MAKERMATIC)
            gStudioSelection = STUDIO_OPTION_DIY_DATA;
    }

    /* The cursor goes to the selected option's button (layout x and y of
     * record gStudioSelection). */
    studio->buttons[STUDIO_BUTTON_CURSOR].x = *(s16 *)(target_021dfdaa + gStudioSelection * LAYOUT_BYTES);
    studio->buttons[STUDIO_BUTTON_CURSOR].y = *(s16 *)(target_021dfdac + gStudioSelection * LAYOUT_BYTES);
    SetEntryAnimation(&studio->buttons[STUDIO_BUTTON_CURSOR], gStudioSelection, 0);
    for (i = 0; i < STUDIO_OPTIONS; i++) {
        if (i == gStudioSelection)
            SetEntryAnimation(&studio->buttons[i + STUDIO_BUTTON_HIGHLIGHT], 0, 1);
        else
            SetEntryAnimation(&studio->buttons[i + STUDIO_BUTTON_HIGHLIGHT], 0, 0);
    }

    if (studio->makingUnlocked == 0 && (SAVE_FLAGS & STUDIO_SAVE_FLAG_LESSON_SHOWN) == 0) {
        SAVE_FLAGS |= STUDIO_SAVE_FLAG_LESSON_SHOWN;
        gSaveManagerHigh.dirty = 1;
        OpenLessonFirstMessage(studio);
    } else {
        ShowStudioOptionMessage(studio);
    }

    if (gSaveManagerHigh.dirty)
        CommitSaveWithWorkerSync(&gSaveManager);

    /* The calendar: year (from 2000), month and day without a leading zero,
     * and the day of the week. */
    GetDateTimeFields(GetLatestDate(), &year, &month, &mday, &wday);
    year += 2000;
    SHOW_DIGIT(STUDIO_INFO_YEAR + 0, year / 1000);
    SHOW_DIGIT(STUDIO_INFO_YEAR + 1, year % 1000 / 100);
    SHOW_DIGIT(STUDIO_INFO_YEAR + 2, year % 100 / 10);
    SHOW_DIGIT(STUDIO_INFO_YEAR + 3, year % 10);
    if (month < 10)
        SetControlVisibility(&studio->infoSprites[STUDIO_INFO_MONTH_TENS], 0);
    SHOW_DIGIT(STUDIO_INFO_MONTH, month % 10);
    if (mday < 10)
        SetControlVisibility(&studio->infoSprites[STUDIO_INFO_DAY_TENS], 0);
    SHOW_DIGIT(STUDIO_INFO_DAY_TENS, mday / 10);
    SHOW_DIGIT(STUDIO_INFO_DAY, mday % 10);
    SetSpriteAnimationIndex(studio->infoSprites[STUDIO_INFO_WEEKDAY].image,
                            (s16)(wday + STUDIO_WEEKDAY_ANIMATION));

    CheckFileExistsWhenIdle(target_020ca010, 0x15);
    StartScreenFadeOnce(target_020ca010, 0x150);
}
