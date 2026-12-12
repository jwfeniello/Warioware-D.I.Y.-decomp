/* WarioWare D.I.Y., ARM946E-S. Scene init routine (ov018). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSongArrangementScene ov018_021ed9a0_usa_Function
#define SetControlVisibility target_0200ea20
#define AttachChildToVector_02010eb0 target_02010eb0
#define LoadScreenTilemap target_02009380
#define FillTilemapRange target_02008e20
#define LoadBgPaletteSlot target_020085c0
#define gMusicSong target_021a2c1c
#define SetEntryAnimation target_02011960
#define SetSpriteAnimationIndex target_0200aa2c
#define IsArrangementMode5 target_021f7928
#define gMessageBank target_021a2760
#define LoadMessageBank target_0200c2e0
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
#define SetSceneLayerParams target_02008ddc
#define LoadTwoResources target_0200136c
#define LoadCharacterGraphicsFile target_020088e0
#define LoadSceneCharResource target_0200aff0
#define _s32_div_f target_020b3f68
#define IsSoundOptionFlag3Clear target_021f7a04
#define ReleaseSongArrangementResources target_021eeb3c
#define InitializeScenePromptControls target_02035678
#define GetMessageString target_0200c3cc
#define DestructSceneBase target_02003b50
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
#define GetCurrentSoundSelectionByte target_021f78a0
#define DrawSpriteText_0203753c target_0203753c
#define GetCurrentSoundSelectionValue target_021f78e4
#define HasActiveSoundPattern target_021f7958
#define UpdateSoundPatternHighlights target_021f4510
#define RefreshArrangementBarControls_021f3af0 target_021f3af0
#define IsArrangementModeAtMost2 target_021f79a0
#define InitializePromptTextLayers target_02038e58
#define SetPromptTextImmediate target_02039814
#define HideElementAtD4C target_0203984c
#define InitSceneSubobjectD4C target_02039934
#define SetDefaultMusicControlPositions target_021f7338
#define CheckFileExistsWhenIdle target_0200604c
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/music.h"

extern "C" void ReleaseSongArrangementResources(...);
extern "C" void InitializeScenePromptControls(...);
extern "C" void LoadMessageBank(...);
extern "C" s32 GetMessageString(...);
extern "C" void DestructSceneBase(...);
extern "C" void ApplyDisplaySettings(...);
extern "C" void SetSceneLayerParams(...);
extern "C" void LoadTwoResources(...);
extern "C" s32 GetSpriteShapeSizeIndex(...);
extern "C" void LoadSceneResourceDefault(...);
extern "C" void LoadCharacterGraphicsFile(...);
extern "C" void LoadSceneCharResource(...);
extern "C" void ResetBackgroundLayers(...);
extern "C" void FillTilemapRange(...);
extern "C" s32 IsArrangementMode5(...);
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
extern "C" s32 GetCurrentSoundSelectionByte(...);
extern "C" s32 _s32_div_f(...);
extern "C" void SetEntryAnimation(...);
extern "C" void DrawSpriteText_0203753c(...);
extern "C" s32 GetCurrentSoundSelectionValue(...);
extern "C" s32 IsSoundOptionFlag3Clear(...);
extern "C" void SetSpriteAnimationIndex(...);
extern "C" s32 IsSoundPatternInactive_021ed3c8(...);
extern "C" s32 HasActiveSoundPattern(...);
extern "C" void UpdateSoundPatternHighlights(...);
extern "C" void RefreshArrangementBarControls_021f3af0(...);
extern "C" s32 IsArrangementModeAtMost2(...);
extern "C" void InitializePromptTextLayers(...);
extern "C" void SetPromptTextImmediate(...);
extern "C" void HideElementAtD4C(...);
extern "C" void InitSceneSubobjectD4C(...);
extern "C" void SetDefaultMusicControlPositions(...);
extern "C" void CheckFileExistsWhenIdle(...);
extern "C" void ShowControlWithParams(...);

extern "C" u8 gMessageBank[];
extern "C" u8 target_020c94f4[];
extern "C" u8 target_021a0af8[];
extern "C" u8 target_0220c2dc[];
extern "C" u8 target_021a0a6c[];
extern "C" u8 target_0220c2e8[];
extern "C" u8 target_0220c2f4[];
extern "C" u8 target_0220c300[];
extern "C" u8 target_0220c30c[];
extern "C" u8 target_021a0ad0[];
extern "C" u8 target_021a0b5c[];
extern "C" u8 target_021a0ae4[];
extern "C" u8 target_021a0b0c[];
extern "C" u8 target_021a0b20[];
extern "C" u8 target_021a0b34[];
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
extern "C" u8 target_0220a244[];
extern "C" MusicSong *gMusicSong;
extern "C" u8 target_0220ad1c[];
extern "C" u8 target_0220a8a4[];
extern "C" u8 target_0220a69c[];
extern "C" u8 target_0220a964[];
extern "C" u8 target_0220a71c[];
extern "C" u8 target_0220a79c[];
extern "C" u8 target_021ff1ac[];
extern "C" u8 target_0220b5dc[];
extern "C" u8 target_0220ac1c[];
extern "C" u8 target_021ff5ac[];
extern "C" u8 target_021ff02c[];
extern "C" u8 target_0220b29c[];
extern "C" u8 target_0220ae9c[];
extern "C" u8 target_0220b09c[];
extern "C" u8 target_021fefec[];
extern "C" u8 *target_021a2c20;
extern "C" u8 target_021a2b6b;
extern "C" u8 target_021a2b75;
extern "C" s32 target_021a2bfc;
extern "C" s32 target_021a2c24;
extern "C" u8 target_020bfc00[];
extern "C" u8 target_020ca010[];

struct V2 { s32 w[2]; };
struct Gadget {
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
    virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
    virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
    virtual void m12(); virtual void m13();
    virtual void Attach(void *, u8 *);
};
struct Head { u8 pad[0x38]; };
struct Part { u8 data[4]; };
struct Scene : Head, Part {};
#pragma always_inline on

#define P(o) (editor + (o))
#define W(o) (*(s32 *)(editor + (o)))
#define H(o) (*(u16 *)(editor + (o)))
#define B(o) (*(u8 *)(editor + (o)))
#define GW(g, o) (*(s32 *)((g) + (o)))
#define SUB38 ((u8 *)static_cast<Part *>((Scene *)editor))
#define RES0 W(0x24d0)
#define RES1 W(0x24d4)
#define LOAD_ANIM(a, b, c, d) AttachSpriteWidgetToVector(P(a), P(b), c, d, SUB38, RES0, RES1, 0)
#define LOAD_PAL(id, name) LoadSceneResourceDefault(target_021a0a6c + GetSpriteShapeSizeIndex(id) * 0xc, name, 0)
#define NO_EXTRA_FLAGS (target_021a2b6b == 0 && target_021a2b75 == 0 && B(0x1c9e4) == 0)
/* Widget n of the 0x170-byte widgets at 0xE66C: 0-23 one per arrangement
 * slot, 25-48 a second one per slot (slot + 0x19). */
#define SLOT(n) (((u8 (*)[0x170])P(0xe66c))[n])

/* Builds the song arrangement screen of the music editor: loads messages,
 * display settings, tilemaps, palettes and the widget sets, attaches them to
 * the editor's widget list (0x38), stores gMusicSong at 0xA810, then sets the
 * widgets from the song: arrangement slots past pattern_slots are hidden, and
 * in mode 5 (or when target_021a2c24 is 1) the slots whose pattern is not
 * inactive (IsSoundPatternInactive_021ed3c8) get animation 0x151. */
extern "C" void InitSongArrangementScene(u8 *editor)
{
    u8 *g;
    s32 i;
    s32 n;
    s32 r;
    s32 v;

    ReleaseSongArrangementResources(editor);
    InitializeScenePromptControls(editor);
    LoadMessageBank(gMessageBank, 0x16);
    LoadMessageBank(gMessageBank, 0x17);
    LoadMessageBank(gMessageBank, 0x13);
    DestructSceneBase(target_020c94f4);
    g = target_020c94f4;
    GW(g, 0x130) = 0;
    GW(g, 0x158) = 3;
    GW(g, 0x170) = 3;
    GW(g, 0x188) = 1;
    GW(g, 0x18c) = 0;
    GW(g, 0x174) = 1;
    GW(g, 0x198) = 2;
    GW(g, 0x10) = 0x17;
    GW(g, 0x138) = 0x1f;
    ApplyDisplaySettings(target_020c94f4);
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
    ResetBackgroundLayers(target_021a0ad0);
    SetSceneLayerParams(target_021a0b5c, 3, 0);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x24] = 1;
    target_021a0ad0[0x38] = 1;
    target_021a0ad0[0x4c] = 1;
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x74] = 1;
    target_021a0ad0[0x88] = 1;
    target_021a0ad0[0x9c] = 1;
    FillTilemapRange(target_021a0ae4, 0);
    FillTilemapRange(target_021a0af8, 0);
    FillTilemapRange(target_021a0b0c, 0);
    FillTilemapRange(target_021a0b20, 0);
    FillTilemapRange(target_021a0b34, 0);
    FillTilemapRange(target_021a0b48, 0);
    FillTilemapRange(target_021a0b5c, 0);
    if (IsArrangementMode5(editor) != 0) {
        LoadScreenTilemap(target_021a0ad0, target_0220c318, 0, 0);
    } else {
        LoadScreenTilemap(target_021a0ad0, target_0220c324, 0, 0);
    }
    LoadScreenTilemap(target_021a0b20, target_0220c330, 0, 0);
    LoadScreenTilemap(target_021a0b5c, target_0220c33c, 0, 0);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x9c] = 1;
    LoadScreenTilemap(P(0x2528), target_0220c33c, 0, 0);
    LoadScreenTilemap(P(0x253c), target_0220c34c, 0, 0);
    LoadScreenTilemap(P(0x2550), target_0220c35c, 0, 0);
    LoadScreenTilemap(P(0x2564), target_0220c36c, 0, 0);
    W(0x24c8) = LoadAndRegisterPaletteFile(P(0x24d0), target_0220c37c, 1);
    W(0x24cc) = LoadAndRegisterTextureFile(P(0x24d4), target_0220c388, 1);
    LoadTwoResources(target_0220c394);
    LoadCanvasCharFileWithFormat(P(0x24d8), target_0220c3a0, 0, 0);
    LoadScreenTilemap(P(0x2500), target_0220c3b4, 0, 0);
    LoadScreenTilemap(P(0x2514), target_0220c3c8, 0, 0);
    LoadBgPaletteSlot(0x14, 0);
    LoadBgPaletteSlot(0x15, 0);
    LoadBgPaletteSlot(0x16, 0);
    LoadBgPaletteSlot(0x17, 0);
    LoadBgPaletteSlot(0x24, 0);
    LoadBgPaletteSlot(0x25, 0);
    LoadBgPaletteSlot(0x26, 0);
    LoadBgPaletteSlot(0x27, 0);
    InitWidgets(P(0x25a8), RES0, RES1, 0, 0x29);
    *(u8 **)P(0x2600) = SUB38;
    g = target_0220a244;
    {
        V2 a, b;
        a.w[0] = GW(g, 0x290);
        a.w[1] = GW(g, 0x294) - 0x70;
        *(V2 *)P(0xa824) = a;
        b.w[0] = GW(g, 0x288);
        b.w[1] = GW(g, 0x28c) - 0x70;
        *(V2 *)P(0xa82c) = b;
    }
    *(MusicSong **)P(0xa810) = gMusicSong;
    W(0xa814) = 0;
    W(0xa818) = 0;

    LOAD_ANIM(0xaecc, 0xafa4, target_0220ad1c, 6);
    LOAD_ANIM(0xb844, 0xb91c, target_0220a8a4, 3);
    LOAD_ANIM(0xbd6c, 0xbe44, target_0220a69c, 2);
    LOAD_ANIM(0xc124, 0xc1fc, target_0220a964, 3);
    LOAD_ANIM(0xc64c, 0xc724, target_0220a71c, 2);
    LOAD_ANIM(0xca04, 0xcadc, target_0220a79c, 2);
    LOAD_ANIM(0xcdbc, 0xce94, target_021ff1ac, 0x10);
    LOAD_ANIM(0xe594, 0xe66c, target_0220b5dc, 0x34);
    LOAD_ANIM(0xa834, 0xa90c, target_0220ac1c, 4);
    LOAD_ANIM(0x1312c, 0x13204, target_021ff5ac, 0x3b);
    LOAD_ANIM(0x186d4, 0x187ac, target_021ff02c, 6);
    LOAD_ANIM(0x1904c, 0x19124, target_0220b29c, 0xd);
    LOAD_ANIM(0x1a3d4, 0x1a4ac, target_0220ae9c, 8);
    LOAD_ANIM(0x1b02c, 0x1b104, target_0220b09c, 8);

    AttachChildToVector_02010eb0(P(0x38), P(0xaecc));
    AttachChildToVector_02010eb0(P(0x38), P(0xb844));
    AttachChildToVector_02010eb0(P(0x38), P(0xbd6c));
    AttachChildToVector_02010eb0(P(0x38), P(0xc64c));
    AttachChildToVector_02010eb0(P(0x38), P(0xcdbc));
    AttachChildToVector_02010eb0(P(0x38), P(0x186d4));
    AttachChildToVector_02010eb0(P(0x38), P(0xe594));
    AttachChildToVector_02010eb0(P(0x38), P(0xca04));
    AttachChildToVector_02010eb0(P(0x38), P(0x1312c));
    AttachChildToVector_02010eb0(P(0x38), P(0xc124));
    AttachChildToVector_02010eb0(P(0x38), P(0xc84));
    AttachChildToVector_02010eb0(P(0x38), P(0x19c));
    AttachChildToVector_02010eb0(P(0x38), P(0xa834));
    AttachChildToVector_02010eb0(P(0x38), P(0x1904c));
    AttachChildToVector_02010eb0(P(0x38), P(0x1a3d4));
    AttachChildToVector_02010eb0(P(0x38), P(0x1b02c));
    AttachChildToVector_02010eb0(P(0x38), P(0x25a8));
    AttachChildToVector_02010eb0(P(0x38), P(0x1bd60));
    AttachChildToVector_02010eb0(P(0x38), P(0xedc));
    AttachChildToVector_02010eb0(P(0x38), P(0x1bed0));
    AttachChildToVector_02010eb0(P(0x38), P(0x1bc84));
    AttachChildToVector_02010eb0(P(0x38), P(0x1c2c0));

    if (CheckScriptSceneReady(P(0x1c2c0)) != 0) {
        InitSceneScriptControls(editor);
        HideControlAndRefresh(P(0x1bed0));
        *(u8 **)P(0x1bf28) = SUB38;
        SetSpriteAnimParams(P(0x1bd60), RES0, RES1, 0);
        ((Gadget *)P(0x1bd60))->Attach(target_021fefec, SUB38);
        SetControlVisibility(P(0x1bd60), 0);
        B(0x1bd78) = 1;
        InitSceneScriptSpriteControl(P(0x1c2c0), RES0, RES1, 0, 0);
        *(u8 **)P(0x1c318) = SUB38;
        *(u8 **)P(0x1c3d8) = P(0x1bc84);
        *(u8 **)P(0x1c3dc) = P(0xedc);
        *(u8 **)P(0x1c3e0) = P(0x1bd60);
        *(u8 **)P(0x1c3e4) = P(0x1bed0);
        *(u8 **)P(0x1c3d4) = P(0x19c);
        *(u8 **)P(0x1c3d0) = P(0x2500);
        H(0x1c398) = 0x220;
    }
    *(u8 **)P(0x1bcdc) = SUB38;
    B(0x1bca5) = (u8)((B(0x1bca5) & ~1) | 1);
    RefreshArrangementBarImages(editor);

    n = GetCurrentSoundSelectionByte(editor);
    if (n == 0) {
        v = 0xab;
    } else if ((u32)n < 6) {
        v = _s32_div_f(n * 0x24, 6) + 0xab;
    } else {
        v = _s32_div_f((n - 6) * 0x24, 0xc) + 0xcf;
    }
    H(0xb6e8) = (u16)v;
    SetEntryAnimation(P(0xd454), 0, n);
    g = target_021a2c20;
    g[0x34] = 0;
    DrawSpriteText_0203753c(P(0xd004), g + 0x1c);

    if (GetCurrentSoundSelectionValue(editor) != 0) {
        SetControlVisibility(P(0xda14), 0);
        SetControlVisibility(P(0xdb84), 1);
        if (IsSoundOptionFlag3Clear(editor) == 0) {
            SetEntryAnimation(P(0xb114), 0, 5);
        } else {
            SetEntryAnimation(P(0xb114), 0, 2);
        }
        if (!NO_EXTRA_FLAGS) {
            SetSpriteAnimationIndex(P(0xdc4c), 0x92);
        } else {
            SetSpriteAnimationIndex(P(0xdc4c), 0x91);
        }
    } else {
        SetControlVisibility(P(0xda14), 1);
        SetControlVisibility(P(0xdb84), 0);
        if (IsSoundOptionFlag3Clear(editor) == 0) {
            SetEntryAnimation(P(0xb114), 0, 4);
        }
        H(0xd5d8) = 0xa2;
        H(0xd5da) = H(0xd5d8) - 0xb7;
        if (!NO_EXTRA_FLAGS) {
            SetSpriteAnimationIndex(P(0xdadc), 0x8f);
        }
    }
    if (target_021a2b75 != 0) {
        SetSpriteAnimationIndex(P(0xddbc), 0xb0);
    }
    if (IsSoundPatternInactive_021ed3c8(gMusicSong, target_021a2bfc) != 0) {
        SetControlVisibility(P(0xb844), 1);
        SetControlVisibility(P(0xbd6c), 0);
    } else {
        SetControlVisibility(P(0xb844), 0);
        SetControlVisibility(P(0xbd6c), 1);
    }
    if (HasActiveSoundPattern(editor) != 0) {
        SetControlVisibility(P(0xb91c), 1);
    } else {
        SetControlVisibility(P(0xb91c), 0);
    }
    SetControlVisibility(P(0xc64c), 0);
    SetControlVisibility(P(0xc124), 0);
    SetEntryAnimation(P(0xd2e4), 0, target_021a2c24);

    if (target_021a2c24 == 1 || IsArrangementMode5(editor) != 0) {
        for (i = 0; i < (u8)gMusicSong->pattern_slots; i++) {
            /* gMusicSong is re-read through a volatile access to match. */
            if (IsSoundPatternInactive_021ed3c8(*(MusicSong *volatile *)&gMusicSong, i) == 0) {
                /* e + 0xAC8 is SLOT(i + 0x19) + 0x6C, written this way to match. */
                u8 *e = editor + i * 0x170 + 0x10000;
                *(V2 *)(e + 0xac8) = *(V2 *)target_020bfc00;
                SetSpriteAnimationIndex(SLOT(i + 0x19) + 0xc8, 0x151);
            }
        }
        SetControlVisibility(P(0xca04), 0);
    }
    if (IsArrangementMode5(editor) == 0) {
        UpdateSoundPatternHighlights(editor);
    } else {
        for (i = 0; i < (u8)gMusicSong->pattern_slots; i++) {
            u16 *h = (u16 *)(SLOT(i + 0x19) + 0x164);
            *h = (u16)(*h & ~0xf000);
        }
    }
    RefreshArrangementBarControls_021f3af0(editor);
    SetControlVisibility(P(0x12fbc), 0);
    for (i = (u8)gMusicSong->pattern_slots; i < MUSIC_PATTERNS; i++) {
        SetControlVisibility(SLOT(i + 0x19), 0);
        SetControlVisibility(SLOT(i), 0);
    }
    if (IsArrangementModeAtMost2(editor) != 0) {
        SetControlVisibility(P(0xb284), 0);
        SetControlVisibility(P(0xb3f4), 0);
        SetControlVisibility(P(0xb564), 0);
        SetControlVisibility(P(0xb6d4), 0);
        SetControlVisibility(P(0xd454), 0);
        SetControlVisibility(P(0x186d4), 0);
    }
    InitializePromptTextLayers(editor, 0, 0, 1);
    if (IsArrangementMode5(editor) == 0 && target_021a2c24 != 3) {
        r = GetMessageString(gMessageBank, 0x170008);
        SetPromptTextImmediate(editor, r);
    }
    HideElementAtD4C(editor);
    InitSceneSubobjectD4C(editor);
    SetControlVisibility(P(0x1904c), 0);
    SetControlVisibility(P(0x1a3d4), 0);
    SetControlVisibility(P(0x1b02c), 0);
    SetControlVisibility(P(0xad5c), 0);
    SetDefaultMusicControlPositions(editor);
    g = target_0220a244;
    {
        V2 c;
        c.w[0] = GW(g, 0x280);
        c.w[1] = GW(g, 0x284) - 0x70;
        *(V2 *)P(0x1bb70) = c;
    }
    B(0xcddc) &= ~0x20;
    B(0x1314c) &= ~0x20;
    B(0x186f4) &= ~0x20;
    B(0xcddc) &= ~0x10;
    B(0x1314c) &= ~0x10;
    B(0x186f4) &= ~0x10;
    FillTilemapRange(target_021a0b5c, 0);
    CheckFileExistsWhenIdle(target_020ca010, 0x1d);
    ShowControlWithParams(P(0x1bc84), 1, 0x10, 1, 1);
    *(V2 *)P(0x1bd38) = *(V2 *)target_020bfc00;
}
