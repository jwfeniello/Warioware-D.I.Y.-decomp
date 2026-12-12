/* WarioWare D.I.Y., ARM946E-S. Scene init routine (ov018). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSongArrangementScene ov018_021ed9a0_usa_Function
#define SetControlVisibility target_0200ea20
#define AttachChildToVector_02010eb0 target_02010eb0
#define gBgLayers target_021a0ad0
#define LoadScreenTilemap target_02009380
#define FillTilemapRange target_02008e20
#define LoadBgPaletteSlot target_020085c0
#define gMusicSong target_021a2c1c
#define SetEntryAnimation target_02011960
#define SetSpriteAnimationIndex target_0200aa2c
#define IsArrangementHighlighting target_021f7928
#define gMessageBank target_021a2760
#define LoadMessageBank target_0200c2e0
#define IsPatternInUse target_021ed3c8
#define gScreens target_020c94f4
#define gEditLock target_021a2c24
#define SetSceneLayerParams target_02008ddc
#define LoadTwoResources target_0200136c
#define LoadCharacterGraphicsFile target_020088e0
#define LoadSceneCharResource target_0200aff0
#define GetShownSongTempo target_021f78a0
#define _s32_div_f target_020b3f68
#define IsSoundOptionFlag3Clear target_021f7a04
#define gNoCallback target_020bfc00
#define ReleaseSongArrangementResources target_021eeb3c
#define InitializeScenePromptControls target_02035678
#define GetMessageString target_0200c3cc
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define ResetBackgroundLayers target_02009b20
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define LoadCanvasCharFileWithFormat target_01ff8540
#define InitWidgets target_021de834
#define AttachSpriteWidgetToVector target_020114b0
#define CheckScriptSceneReady target_02046d6c
#define InitSceneScriptControls target_02039d9c
#define HideControlAndRefresh target_02045e50
#define SetSpriteAnimParams target_020118bc
#define InitSceneScriptSpriteControl target_02046ca8
#define RefreshArrangementBarImages target_021f3560
#define DrawSpriteText_0203753c target_0203753c
#define GetShownSongOption target_021f78e4
#define HasBlankPatternSlot target_021f7958
#define UpdateSoundPatternHighlights target_021f4510
#define RefreshArrangementBarControls_021f3af0 target_021f3af0
#define IsArrangementModeAtMost2 target_021f79a0
#define InitializePromptTextLayers target_02038e58
#define SetPromptTextImmediate target_02039814
#define HideElementAtD4C target_0203984c
#define InitSceneSubobjectD4C target_02039934
#define ResetArrangementPickerCursors target_021f7338
#define CheckFileExistsWhenIdle target_0200604c
#define ShowControlWithParams target_02012198
#define gPalettes target_021a0a6c
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
#define gArrangementLayout target_0220b5dc
#define gArrangementSelectedSlot target_021a2bfc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern "C" void ReleaseSongArrangementResources(...);
extern "C" void InitializeScenePromptControls(...);
extern "C" void LoadMessageBank(...);
extern "C" s32 GetMessageString(...);
extern "C" void ResetScreenSettings(...);
extern "C" void ApplyDisplaySettings(...);
extern "C" void SetSceneLayerParams(...);
extern "C" void LoadTwoResources(...);
extern "C" s32 GetSpriteShapeSizeIndex(...);
extern "C" void LoadSceneResourceDefault(...);
extern "C" void LoadCharacterGraphicsFile(...);
extern "C" void LoadSceneCharResource(...);
extern "C" void ResetBackgroundLayers(...);
extern "C" void FillTilemapRange(...);
extern "C" s32 IsArrangementHighlighting(...);
extern "C" void LoadScreenTilemap(...);
extern "C" s32 LoadAndRegisterPaletteFile(...);
extern "C" s32 LoadAndRegisterTextureFile(...);
extern "C" void LoadCanvasCharFileWithFormat(...);
extern "C" void LoadBgPaletteSlot(...);
extern "C" void InitWidgets(...);
extern "C" void AttachSpriteWidgetToVector(...);
extern "C" s32 AttachChildToVector_02010eb0(...);
extern "C" s32 CheckScriptSceneReady(...);
extern "C" void InitSceneScriptControls(...);
extern "C" void HideControlAndRefresh(...);
extern "C" void SetSpriteAnimParams(...);
extern "C" void SetControlVisibility(...);
extern "C" void InitSceneScriptSpriteControl(...);
extern "C" void RefreshArrangementBarImages(...);
extern "C" s32 GetShownSongTempo(...);
extern "C" s32 _s32_div_f(...);
extern "C" void SetEntryAnimation(...);
extern "C" void DrawSpriteText_0203753c(...);
extern "C" s32 GetShownSongOption(...);
extern "C" s32 IsSoundOptionFlag3Clear(...);
extern "C" void SetSpriteAnimationIndex(...);
extern "C" s32 IsPatternInUse(...);
extern "C" s32 HasBlankPatternSlot(...);
extern "C" void UpdateSoundPatternHighlights(...);
extern "C" void RefreshArrangementBarControls_021f3af0(...);
extern "C" s32 IsArrangementModeAtMost2(...);
extern "C" void InitializePromptTextLayers(...);
extern "C" void SetPromptTextImmediate(...);
extern "C" void HideElementAtD4C(...);
extern "C" void InitSceneSubobjectD4C(...);
extern "C" void ResetArrangementPickerCursors(...);
extern "C" void CheckFileExistsWhenIdle(...);
extern "C" void ShowControlWithParams(...);

/* Graphics state and resource names (file name strings in 0220c2dc and
 * after). */
extern "C" u8 gMessageBank[];
extern "C" u8 gScreens[];   /* display settings */
extern "C" u8 target_021a0af8[];
extern "C" u8 target_0220c2dc[];
extern "C" u8 gPalettes[];
extern "C" u8 target_0220c2e8[];
extern "C" u8 target_0220c2f4[];
extern "C" u8 target_0220c300[];
extern "C" u8 target_0220c30c[];
extern "C" u8 gBgLayers[];
extern "C" u8 target_021a0b5c[];
extern "C" u8 gMainBg1[];
extern "C" u8 target_021a0b0c[];
extern "C" u8 target_021a0b20[];
extern "C" u8 gSubBg1[];
extern "C" u8 target_021a0b48[];
extern "C" u8 target_0220c318[];
extern "C" u8 target_0220c324[];
extern "C" u8 target_0220c330[];
extern "C" u8 target_0220c33c[];
extern "C" u8 target_0220c34c[];
extern "C" u8 target_0220c35c[];
extern "C" u8 target_0220c36c[];
extern "C" u8 target_0220c37c[];
extern "C" u8 target_0220c388[];
extern "C" u8 target_0220c394[];
extern "C" u8 target_0220c3a0[];
extern "C" u8 target_0220c3b4[];
extern "C" u8 target_0220c3c8[];
extern "C" MusicCallback target_0220a244[]; /* the arrangement scene's callback table */
extern "C" MusicSong *gMusicSong;
/* Widget layout tables, one per widget array. */
extern "C" u8 target_0220ad1c[];
extern "C" u8 target_0220a8a4[];
extern "C" u8 target_0220a69c[];
extern "C" u8 target_0220a964[];
extern "C" u8 target_0220a71c[];
extern "C" u8 target_0220a79c[];
extern "C" u8 target_021ff1ac[];
extern "C" u8 gArrangementLayout[];
extern "C" u8 target_0220ac1c[];
extern "C" u8 target_021ff5ac[];
extern "C" u8 target_021ff02c[];
extern "C" u8 target_0220b29c[];
extern "C" u8 target_0220ae9c[];
extern "C" u8 target_0220b09c[];
extern "C" u8 target_021fefec[];
extern "C" u8 *target_021a2c20;    /* record whose song is shown; its title is at +0x1C */
extern "C" u8 target_021a2b6b;
extern "C" u8 target_021a2b75;
extern "C" s32 gArrangementSelectedSlot;    /* selected slot */
extern "C" s32 gEditLock;    /* edit lock, MUSIC_EDIT_* */
extern "C" MusicCallback gNoCallback; /* empty callback */
extern "C" u8 target_020ca010[];

struct Gadget {
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
    virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
    virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
    virtual void m12(); virtual void m13();
    virtual void Attach(void *, u8 *);
};
/* The scene seen as a class with its callback receiver at 0x38. */
struct Head { u8 pad[0x38]; };
struct Part { u8 data[4]; };
struct Scene : Head, Part {};
#pragma always_inline on

#define GW(g, o) (*(s32 *)((g) + (o)))
/* The receiver of the scene's callbacks (the base at 0x38). */
#define RECEIVER ((u8 *)static_cast<Part *>((Scene *)scene))
#define PALETTE_FILE (*(s32 *)&scene->paletteFile)
#define TEXTURE_FILE (*(s32 *)&scene->textureFile)
/* Loads the widgets of `list` from a layout table and attaches them. */
#define LOAD_WIDGETS(list, widgets, table, count) \
    AttachSpriteWidgetToVector(&scene->list, scene->widgets, table, count, RECEIVER, PALETTE_FILE, TEXTURE_FILE, 0)
#define LOAD_PAL(id, name) LoadSceneResourceDefault(gPalettes + GetSpriteShapeSizeIndex(id) * 0xc, name, 0)
#define NO_EXTRA_FLAGS (target_021a2b6b == 0 && target_021a2b75 == 0 && scene->otherSongShown == 0)
/* Members of the scene base, of the text panel and of the list control
 * that the header does not name yet, by offset. */
#define BASE_OBJECT(o) ((u8 *)scene + (o))
#define TEXT_PANEL_WORD(o) (*(u8 **)(scene->textPanel + (o)))

#define SLOT_DISABLED_ANIMATION 0x151

/* Builds the song arrangement screen: loads messages, display settings,
 * tilemaps, palettes and the widget sets, attaches them to the scene's
 * widget list (0x38), points the instrument picker at gMusicSong, then
 * sets the widgets from the song: slots past pattern_slots are hidden, and
 * in ARRANGE_HIGHLIGHTING (or when the edit lock is MUSIC_EDIT_LOCKED) the
 * bars of blank patterns (IsPatternInUse 0) get the empty
 * callback and animation 0x151. */
extern "C" void InitSongArrangementScene(ArrangementScene *scene)
{
    u8 *g;
    s32 i;
    s32 n;
    s32 r;
    s32 v;

    ReleaseSongArrangementResources(scene);
    InitializeScenePromptControls(scene);
    LoadMessageBank(gMessageBank, 0x16);
    LoadMessageBank(gMessageBank, 0x17);
    LoadMessageBank(gMessageBank, 0x13);
    ResetScreenSettings(gScreens);
    g = gScreens;
    GW(g, 0x130) = 0;
    GW(g, 0x158) = 3;
    GW(g, 0x170) = 3;
    GW(g, 0x188) = 1;
    GW(g, 0x18c) = 0;
    GW(g, 0x174) = 1;
    GW(g, 0x198) = 2;
    GW(g, 0x10) = 0x17;
    GW(g, 0x138) = 0x1f;
    ApplyDisplaySettings(gScreens);
    SetSceneLayerParams(target_021a0af8, 1, 0);
    LoadTwoResources(target_0220c2dc);
    LOAD_PAL(0x14, target_0220c2e8);
    LOAD_PAL(0x24, target_0220c2e8);
    LOAD_PAL(0x18, target_0220c2f4);
    LOAD_PAL(0x28, target_0220c2f4);
    LoadCharacterGraphicsFile(0x14, target_0220c300, 0, 1);
    LoadCharacterGraphicsFile(0x24, target_0220c300, 0, 1);
    LoadSceneCharResource(0x10, target_0220c30c, 0, 1);
    LoadSceneCharResource(0x20, target_0220c30c, 0, 1);
    ResetBackgroundLayers(gBgLayers);
    SetSceneLayerParams(target_021a0b5c, 3, 0);
    gBgLayers[0x10] = 1;
    gBgLayers[0x24] = 1;
    gBgLayers[0x38] = 1;
    gBgLayers[0x4c] = 1;
    gBgLayers[0x60] = 1;
    gBgLayers[0x74] = 1;
    gBgLayers[0x88] = 1;
    gBgLayers[0x9c] = 1;
    FillTilemapRange(gMainBg1, 0);
    FillTilemapRange(target_021a0af8, 0);
    FillTilemapRange(target_021a0b0c, 0);
    FillTilemapRange(target_021a0b20, 0);
    FillTilemapRange(gSubBg1, 0);
    FillTilemapRange(target_021a0b48, 0);
    FillTilemapRange(target_021a0b5c, 0);
    if (IsArrangementHighlighting(scene) != 0) {
        LoadScreenTilemap(gBgLayers, target_0220c318, 0, 0);
    } else {
        LoadScreenTilemap(gBgLayers, target_0220c324, 0, 0);
    }
    LoadScreenTilemap(target_021a0b20, target_0220c330, 0, 0);
    LoadScreenTilemap(target_021a0b5c, target_0220c33c, 0, 0);
    gBgLayers[0x10] = 1;
    gBgLayers[0x60] = 1;
    gBgLayers[0x9c] = 1;
    LoadScreenTilemap(&scene->images[2], target_0220c33c, 0, 0);
    LoadScreenTilemap(&scene->images[3], target_0220c34c, 0, 0);
    LoadScreenTilemap(&scene->images[4], target_0220c35c, 0, 0);
    LoadScreenTilemap(&scene->images[5], target_0220c36c, 0, 0);
    scene->paletteHandle = LoadAndRegisterPaletteFile(&scene->paletteFile, target_0220c37c, 1);
    scene->textureHandle = LoadAndRegisterTextureFile(&scene->textureFile, target_0220c388, 1);
    LoadTwoResources(target_0220c394);
    LoadCanvasCharFileWithFormat(scene->image24D8, target_0220c3a0, 0, 0);
    LoadScreenTilemap(&scene->images[0], target_0220c3b4, 0, 0);
    LoadScreenTilemap(&scene->images[1], target_0220c3c8, 0, 0);
    LoadBgPaletteSlot(0x14, 0);
    LoadBgPaletteSlot(0x15, 0);
    LoadBgPaletteSlot(0x16, 0);
    LoadBgPaletteSlot(0x17, 0);
    LoadBgPaletteSlot(0x24, 0);
    LoadBgPaletteSlot(0x25, 0);
    LoadBgPaletteSlot(0x26, 0);
    LoadBgPaletteSlot(0x27, 0);
    InitWidgets(&scene->picker, PALETTE_FILE, TEXTURE_FILE, 0, 0x29);
    scene->picker.base.owner = RECEIVER;
    {
        MusicCallback a, b;
        a.word[0] = target_0220a244[82].word[0];
        a.word[1] = target_0220a244[82].word[1] - 0x70;
        scene->picker.onInstrumentSelect = a;
        b.word[0] = target_0220a244[81].word[0];
        b.word[1] = target_0220a244[81].word[1] - 0x70;
        scene->picker.onGroupSelect = b;
    }
    scene->picker.song = gMusicSong;
    scene->picker.pattern = 0;
    scene->picker.track = 0;

    LOAD_WIDGETS(songSettingsList, songSettings, target_0220ad1c, 6);
    LOAD_WIDGETS(usedSlotMenu, usedSlotButtons, target_0220a8a4, 3);
    LOAD_WIDGETS(blankSlotMenu, blankSlotButtons, target_0220a69c, 2);
    LOAD_WIDGETS(listC124, widgetsC1FC, target_0220a964, 3);
    LOAD_WIDGETS(listC64C, widgetsC724, target_0220a71c, 2);
    LOAD_WIDGETS(listCA04, widgetsCADC, target_0220a79c, 2);
    LOAD_WIDGETS(listCDBC, widgetsCE94, target_021ff1ac, 0x10);
    LOAD_WIDGETS(widgetList, widgets, gArrangementLayout, ARRANGE_WIDGETS);
    LOAD_WIDGETS(listA834, widgetsA90C, target_0220ac1c, 4);
    LOAD_WIDGETS(beatMarkList, beatMarks, target_021ff5ac, 0x3b);
    LOAD_WIDGETS(timeDigitList, timeDigits, target_021ff02c, 6);
    LOAD_WIDGETS(trackPickerList, trackPicker, target_0220b29c, 0xd);
    LOAD_WIDGETS(volumePickerList, volumePicker, target_0220ae9c, 8);
    LOAD_WIDGETS(panPickerList, panPicker, target_0220b09c, 8);

    AttachChildToVector_02010eb0(&scene->vtable38, &scene->songSettingsList);
    AttachChildToVector_02010eb0(&scene->vtable38, &scene->usedSlotMenu);
    AttachChildToVector_02010eb0(&scene->vtable38, &scene->blankSlotMenu);
    AttachChildToVector_02010eb0(&scene->vtable38, &scene->listC64C);
    AttachChildToVector_02010eb0(&scene->vtable38, &scene->listCDBC);
    AttachChildToVector_02010eb0(&scene->vtable38, &scene->timeDigitList);
    AttachChildToVector_02010eb0(&scene->vtable38, &scene->widgetList);
    AttachChildToVector_02010eb0(&scene->vtable38, &scene->listCA04);
    AttachChildToVector_02010eb0(&scene->vtable38, &scene->beatMarkList);
    AttachChildToVector_02010eb0(&scene->vtable38, &scene->listC124);
    AttachChildToVector_02010eb0(&scene->vtable38, scene->object0C84);
    AttachChildToVector_02010eb0(&scene->vtable38, BASE_OBJECT(0x19c));
    AttachChildToVector_02010eb0(&scene->vtable38, &scene->listA834);
    AttachChildToVector_02010eb0(&scene->vtable38, &scene->trackPickerList);
    AttachChildToVector_02010eb0(&scene->vtable38, &scene->volumePickerList);
    AttachChildToVector_02010eb0(&scene->vtable38, &scene->panPickerList);
    AttachChildToVector_02010eb0(&scene->vtable38, &scene->picker);
    AttachChildToVector_02010eb0(&scene->vtable38, &scene->widget1BD60);
    AttachChildToVector_02010eb0(&scene->vtable38, BASE_OBJECT(0xedc));
    AttachChildToVector_02010eb0(&scene->vtable38, scene->sceneObject);
    AttachChildToVector_02010eb0(&scene->vtable38, scene->listControl);
    AttachChildToVector_02010eb0(&scene->vtable38, scene->textPanel);

    if (CheckScriptSceneReady(scene->textPanel) != 0) {
        InitSceneScriptControls(scene);
        HideControlAndRefresh(scene->sceneObject);
        *(u8 **)(scene->sceneObject + 0x58) = RECEIVER;
        SetSpriteAnimParams(&scene->widget1BD60, PALETTE_FILE, TEXTURE_FILE, 0);
        ((Gadget *)&scene->widget1BD60)->Attach(target_021fefec, RECEIVER);
        SetControlVisibility(&scene->widget1BD60, 0);
        ((u8 *)&scene->widget1BD60)[0x18] = 1;
        InitSceneScriptSpriteControl(scene->textPanel, PALETTE_FILE, TEXTURE_FILE, 0, 0);
        TEXT_PANEL_WORD(0x58) = RECEIVER;
        TEXT_PANEL_WORD(0x118) = scene->listControl;
        TEXT_PANEL_WORD(0x11c) = BASE_OBJECT(0xedc);
        TEXT_PANEL_WORD(0x120) = (u8 *)&scene->widget1BD60;
        TEXT_PANEL_WORD(0x124) = scene->sceneObject;
        TEXT_PANEL_WORD(0x114) = BASE_OBJECT(0x19c);
        TEXT_PANEL_WORD(0x110) = (u8 *)&scene->images[0];
        *(u16 *)(scene->textPanel + 0xd8) = 0x220;
    }
    *(u8 **)(scene->listControl + 0x58) = RECEIVER;
    scene->listControl[0x21] = (u8)((scene->listControl[0x21] & ~1) | 1);
    RefreshArrangementBarImages(scene);

    /* The tempo slider knob (songSettings[5]): x 0xAB for tempo index 0,
     * 36 px over indexes 0-6 (6 is 120 BPM) and 36 px over 6-18.
     * GetShownSongTempo returns the shown song's tempo. */
    n = GetShownSongTempo(scene);
    if (n == 0) {
        v = 0xab;
    } else if ((u32)n < 6) {
        v = _s32_div_f(n * 0x24, 6) + 0xab;
    } else {
        v = _s32_div_f((n - 6) * 0x24, 0xc) + 0xcf;
    }
    scene->songSettings[5].x = (u16)v;
    SetEntryAnimation(&scene->widgetsCE94[4], 0, n);
    g = target_021a2c20;
    g[0x34] = 0;
    DrawSpriteText_0203753c(&scene->widgetsCE94[1], g + 0x1c);

    if (GetShownSongOption(scene) != 0) {
        SetControlVisibility(&scene->widgetsCE94[8], 0);
        SetControlVisibility(&scene->widgetsCE94[9], 1);
        if (IsSoundOptionFlag3Clear(scene) == 0) {
            SetEntryAnimation(&scene->songSettings[1], 0, 5);
        } else {
            SetEntryAnimation(&scene->songSettings[1], 0, 2);
        }
        if (!NO_EXTRA_FLAGS) {
            SetSpriteAnimationIndex(scene->widgetsCE94[9].image, 0x92);
        } else {
            SetSpriteAnimationIndex(scene->widgetsCE94[9].image, 0x91);
        }
    } else {
        SetControlVisibility(&scene->widgetsCE94[8], 1);
        SetControlVisibility(&scene->widgetsCE94[9], 0);
        if (IsSoundOptionFlag3Clear(scene) == 0) {
            SetEntryAnimation(&scene->songSettings[1], 0, 4);
        }
        scene->widgetsCE94[5].x = 0xa2;
        scene->widgetsCE94[5].y = (u16)scene->widgetsCE94[5].x - 0xb7;
        if (!NO_EXTRA_FLAGS) {
            SetSpriteAnimationIndex(scene->widgetsCE94[8].image, 0x8f);
        }
    }
    if (target_021a2b75 != 0) {
        SetSpriteAnimationIndex(scene->widgetsCE94[10].image, 0xb0);
    }
    if (IsPatternInUse(gMusicSong, gArrangementSelectedSlot) != 0) {
        SetControlVisibility(&scene->usedSlotMenu, 1);
        SetControlVisibility(&scene->blankSlotMenu, 0);
    } else {
        SetControlVisibility(&scene->usedSlotMenu, 0);
        SetControlVisibility(&scene->blankSlotMenu, 1);
    }
    if (HasBlankPatternSlot(scene) != 0) {
        SetControlVisibility(&scene->usedSlotButtons[0], 1);
    } else {
        SetControlVisibility(&scene->usedSlotButtons[0], 0);
    }
    SetControlVisibility(&scene->listC64C, 0);
    SetControlVisibility(&scene->listC124, 0);
    SetEntryAnimation(&scene->widgetsCE94[3], 0, gEditLock);

    if (gEditLock == MUSIC_EDIT_LOCKED || IsArrangementHighlighting(scene) != 0) {
        for (i = 0; i < (u8)gMusicSong->pattern_slots; i++) {
            /* gMusicSong is re-read through a volatile access to match. */
            if (IsPatternInUse(*(MusicSong *volatile *)&gMusicSong, i) == 0) {
                /* e + 0xAC8 is widgets[25 + i].callback6C, written this way
                 * to match; so is the image address added after indexing. */
                u8 *e = (u8 *)scene + i * 0x170 + 0x10000;
                *(MusicCallback *)(e + 0xac8) = gNoCallback;
                SetSpriteAnimationIndex((u8 *)&scene->widgets[ARRANGE_SLOT_WIDGETS + i] + 0xc8 /* image */,
                                        SLOT_DISABLED_ANIMATION);
            }
        }
        SetControlVisibility(&scene->listCA04, 0);
    }
    if (IsArrangementHighlighting(scene) == 0) {
        UpdateSoundPatternHighlights(scene);
    } else {
        for (i = 0; i < (u8)gMusicSong->pattern_slots; i++) {
            /* Palette 0 for each bar, through the halfword at +0x164
             * (tile / palette); the bitfield store compiles differently. */
            u16 *h = (u16 *)((u8 *)&scene->widgets[ARRANGE_SLOT_WIDGETS + i] + 0x164);
            *h = (u16)(*h & ~0xf000);
        }
    }
    RefreshArrangementBarControls_021f3af0(scene);
    SetControlVisibility(&scene->widgets[ARRANGE_PLAYHEAD + 1], 0);
    for (i = (u8)gMusicSong->pattern_slots; i < MUSIC_PATTERNS; i++) {
        SetControlVisibility(&scene->widgets[ARRANGE_SLOT_WIDGETS + i], 0);
        SetControlVisibility(&scene->widgets[i], 0);
    }
    if (IsArrangementModeAtMost2(scene) != 0) {
        SetControlVisibility(&scene->songSettings[2], 0);
        SetControlVisibility(&scene->songSettings[3], 0);
        SetControlVisibility(&scene->songSettings[4], 0);
        SetControlVisibility(&scene->songSettings[5], 0);
        SetControlVisibility(&scene->widgetsCE94[4], 0);
        SetControlVisibility(&scene->timeDigitList, 0);
    }
    InitializePromptTextLayers(scene, 0, 0, 1);
    if (IsArrangementHighlighting(scene) == 0 && gEditLock != 3) {
        r = GetMessageString(gMessageBank, 0x170008);
        SetPromptTextImmediate(scene, r);
    }
    HideElementAtD4C(scene);
    InitSceneSubobjectD4C(scene);
    SetControlVisibility(&scene->trackPickerList, 0);
    SetControlVisibility(&scene->volumePickerList, 0);
    SetControlVisibility(&scene->panPickerList, 0);
    SetControlVisibility(&scene->widgetsA90C[3], 0);
    ResetArrangementPickerCursors(scene);
    {
        MusicCallback c;
        c.word[0] = target_0220a244[80].word[0];
        c.word[1] = target_0220a244[80].word[1] - 0x70;
        scene->panPicker[7].callback5C = c;
    }
    scene->listCDBC.flags &= ~0x20;
    scene->beatMarkList.flags &= ~0x20;
    scene->timeDigitList.flags &= ~0x20;
    scene->listCDBC.flags &= ~0x10;
    scene->beatMarkList.flags &= ~0x10;
    scene->timeDigitList.flags &= ~0x10;
    FillTilemapRange(target_021a0b5c, 0);
    CheckFileExistsWhenIdle(target_020ca010, 0x1d);
    ShowControlWithParams(scene->listControl, 1, 0x10, 1, 1);
    ((MusicListControl *)scene->listControl)->callback = gNoCallback;
}
