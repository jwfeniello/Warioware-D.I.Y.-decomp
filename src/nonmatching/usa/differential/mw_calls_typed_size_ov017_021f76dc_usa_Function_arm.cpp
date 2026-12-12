/* WarioWare D.I.Y., ARM946E-S. Scene init routine (ov017). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetSpriteAnimParams target_020118bc
#define SeekControlAnimationToEnd target_0200e360
#define SetSpriteAnimationIndex target_0200aa2c
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define LoadMessageBank target_0200c2e0
#define SetWidgetPositionY target_0200f610
#define SetWidgetPositionX target_0200f5e0
#define LoadTwoResources target_0200136c
#define LoadBackgroundDefault target_02007f08
#define FreeHeapLocked target_0200274c
#define LoadCanvasCharFileWithFormat target_01ff8540
#define SetControlOffsetYAndRefresh target_0200f67c
#define SetControlVisibility target_0200ea20
#define StartWidgetMotionDefault target_0200d75c
#define ReleaseGraphicsEditorResources_021f88f8 target_021f88f8
#define InitializeScenePromptControls target_02035678
#define GetMessageString target_0200c3cc
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define SetSceneLayerParams target_02008ddc
#define LoadCharacterGraphicsFile target_020088e0
#define LoadSceneCharResource target_0200aff0
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define LoadBgPaletteSlot target_020085c0
#define AttachSpriteWidgetToVector target_020114b0
#define SetScrollXY target_0200f558
#define UpdateAnimationTimer target_0200d814
#define SetEntryAnimation target_02011960
#define CheckScriptSceneReady target_02046d6c
#define InitSceneScriptControls target_02039d9c
#define HideControlAndRefresh target_02045e50
#define InitSceneScriptSpriteControl target_02046ca8
#define InitializeNameKeyboardLayout target_0203ac8c
#define InitSceneMessageWindow target_02038de4
#define InitCanvasSurface target_01ff82f0
#define GetOffset100 target_02031490
#define WritePackedTileRegion target_01ff8bc4
#define InitPreviewDescriptor target_02016854
#define ApplyTextFieldBuffer target_02037518
#define UpdateEditorControlPair target_021fdc98
#define SetObjectAnimationControlsVisibility_021ff690 target_021ff690
#define ResetTextEditorState target_0203b330
#define ClearObjectNameEntry target_02030f94
#define OpenTextInputEditorAlt target_0203b390
#define RestoreGraphicsEditorPositions target_021fbd7c
#define EnableButtonAndRefresh target_0200e47c
#define OpenObjectFrameEditor target_021f8a0c
#define RefreshObjectAnimationControls target_021fe5a8
#define ResetGlobalMask1E8 target_02038dd0
#define SetAnimationCallback target_0200ee5c
#define ShowControlWithParams target_02012198
#define strcmp target_020ab570
#define CheckFileExistsWhenIdle target_0200604c
#define IsSceneEnabled target_02039dbc
#define StartScreenFadeOnce target_02005f30
#define CheckEditorLessonObjectives target_02206ca4
#define StartTransferPromptFromContext target_022010cc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef void (*VFn)(...);

extern "C" void ReleaseGraphicsEditorResources_021f88f8(...);
extern "C" void InitializeScenePromptControls(...);
extern "C" void LoadMessageBank(...);
extern "C" s32 GetMessageString(...);
extern "C" void DestructSceneBase(...);
extern "C" void ApplyDisplaySettings(...);
extern "C" void LoadTwoResources(...);
extern "C" void SetSceneLayerParams(...);
extern "C" void LoadScreenTilemap(...);
extern "C" void LoadBackgroundDefault(...);
extern "C" void LoadCharacterGraphicsFile(...);
extern "C" void LoadSceneCharResource(...);
extern "C" void FillTilemapRange(...);
extern "C" void FreeHeapLocked(...);
extern "C" s32 LoadAndRegisterPaletteFile(...);
extern "C" s32 LoadAndRegisterTextureFile(...);
extern "C" void LoadCanvasCharFileWithFormat(...);
extern "C" void LoadBgPaletteSlot(...);
extern "C" void AttachSpriteWidgetToVector(...);
extern "C" void SetScrollXY(...);
extern "C" void SetWidgetPositionX(...);
extern "C" void SetWidgetPositionY(...);
extern "C" void SetControlOffsetYAndRefresh(...);
extern "C" void SetControlVisibility(...);
extern "C" void AttachChildToVector_02010eb0(...);
extern "C" void SetSpriteAnimParams(...);
extern "C" void SetSpriteAnimationIndex(...);
extern "C" void UpdateAnimationTimer(...);
extern "C" void StartWidgetMotionDefault(...);
extern "C" void SetEntryAnimation(...);
extern "C" s32 CheckScriptSceneReady(...);
extern "C" void InitSceneScriptControls(...);
extern "C" void HideControlAndRefresh(...);
extern "C" void InitSceneScriptSpriteControl(...);
extern "C" void InitializeNameKeyboardLayout(...);
extern "C" void InitSceneMessageWindow(...);
extern "C" void InitCanvasSurface(...);
extern "C" s32 GetOffset100(...);
extern "C" void WritePackedTileRegion(...);
extern "C" void InitPreviewDescriptor(...);
extern "C" void ApplyTextFieldBuffer(...);
extern "C" void UpdateEditorControlPair(...);
extern "C" void SetObjectAnimationControlsVisibility_021ff690(...);
extern "C" void ResetTextEditorState(...);
extern "C" s32 ClearObjectNameEntry(...);
extern "C" void OpenTextInputEditorAlt(...);
extern "C" void RestoreGraphicsEditorPositions(...);
extern "C" void EnableButtonAndRefresh(...);
extern "C" void OpenObjectFrameEditor(...);
extern "C" void RefreshObjectAnimationControls(...);
extern "C" void SeekControlAnimationToEnd(...);
extern "C" void ResetGlobalMask1E8(...);
extern "C" void SetAnimationCallback(...);
extern "C" void ShowControlWithParams(...);
extern "C" s32 strcmp(...);
extern "C" void CheckFileExistsWhenIdle(...);
extern "C" s32 IsSceneEnabled(...);
extern "C" void StartScreenFadeOnce(...);

extern "C" u8 target_021a2760[];
extern "C" u8 target_020c94f4[];
extern "C" s32 target_021a2c24;
extern "C" s32 target_021a2c64;
extern "C" s32 target_021a2c68;
extern "C" u8 *target_021cb850;
extern "C" u8 CheckEditorLessonObjectives[];
extern "C" u8 target_021a0af8[];
extern "C" u8 target_02206cb0[];
extern "C" u8 target_021a0a6c[];
extern "C" u8 target_02206cc0[];
extern "C" u8 target_02206ccc[];
extern "C" u8 target_02206cd8[];
extern "C" u8 target_02206ce8[];
extern "C" u8 target_021a0ad0[];
extern "C" u8 target_021a0ae4[];
extern "C" u8 target_021a0b0c[];
extern "C" u8 target_021a0b20[];
extern "C" u8 target_021a0b34[];
extern "C" u8 target_021a0b48[];
extern "C" u8 target_021a0b5c[];
extern "C" u8 target_02206cf8[];
extern "C" u8 target_02206d04[];
extern "C" u8 target_02206d10[];
extern "C" u8 target_02206d1c[];
extern "C" u8 target_02206d30[];
extern "C" u8 target_02206d48[];
extern "C" u8 target_02206d5c[];
extern "C" u8 target_02206d70[];
extern "C" u8 target_02206d84[];
extern "C" u8 target_02206d98[];
extern "C" u8 target_02205da4[];
extern "C" u8 target_02206424[];
extern "C" u8 target_02206024[];
extern "C" u8 target_02205be4[];
extern "C" u8 target_0220128c[];
extern "C" u8 target_0220154c[];
extern "C" u8 StartTransferPromptFromContext[];
extern "C" u8 target_0220118c[];
extern "C" u8 target_0220120c[];
extern "C" u8 target_0220134c[];
extern "C" u8 target_0220144c[];
extern "C" u8 target_0220110c[];
extern "C" u8 target_02205524[];
extern "C" u8 target_0220114c[];
extern "C" u8 target_020bfc00[];
extern "C" u8 target_020ca010[];

#define P(o) (s + (o))
#define W(o) (*(s32 *)(s + (o)))
#define H(o) (*(u16 *)(s + (o)))
#define B(o) (*(u8 *)(s + (o)))
#define GW(g, o) (*(s32 *)((g) + (o)))
#define SUB38 (s != 0 ? s + 0x38 : (u8 *)0)
#define RES0 W(0x24d0)
#define RES1 W(0x24d4)
#define LOAD_ANIM(a, b, c, d) AttachSpriteWidgetToVector(P(a), P(b), c, d, SUB38, RES0, RES1, 0)
#define VCALL(obj, off) (*(VFn *)(*(u8 **)(obj) + (off)))

extern "C" void ov017_021f76dc_usa_Function(u8 *s)
{
    u8 *g;
    s32 i;
    s32 j;
    s32 flag;
    s32 r;

    ReleaseGraphicsEditorResources_021f88f8(s);
    InitializeScenePromptControls(s);
    LoadMessageBank(target_021a2760, 0x10);
    LoadMessageBank(target_021a2760, 0x11);
    LoadMessageBank(target_021a2760, 0xe);
    LoadMessageBank(target_021a2760, 0xf);
    DestructSceneBase(target_020c94f4);
    g = target_020c94f4;
    GW(g, 0x130) = 0;
    GW(g, 0x138) = 0x1b;
    GW(g, 0x190) = 1;
    GW(g, 0x14c) = 1;
    GW(g, 0x158) = 4;
    GW(g, 0x188) = 5;
    if (target_021a2c24 == 1) {
        GW(g, 0x138) = 0x1b & ~2;
    }
    ApplyDisplaySettings(target_020c94f4);
    LoadTwoResources(CheckEditorLessonObjectives);
    SetSceneLayerParams(target_021a0af8, 1, 0);
    LoadScreenTilemap(P(0x2654), target_02206cb0, 0, 0);
    LoadBackgroundDefault(target_021a0a6c, 0x34, target_02206cc0, 0);
    LoadBackgroundDefault(target_021a0a6c, 0x38, target_02206ccc, 0);
    LoadCharacterGraphicsFile(0x34, target_02206cd8, 0, 1);
    LoadSceneCharResource(0x30, target_02206ce8, 0, 1);
    for (i = 0; i < 8; i++) {
        target_021a0ad0[0x10 + i * 0x14] = 1;
    }
    FillTilemapRange(target_021a0ae4, 0);
    FillTilemapRange(target_021a0af8, 0);
    FillTilemapRange(target_021a0b0c, 0);
    FillTilemapRange(target_021a0b20, 0);
    FillTilemapRange(target_021a0b34, 0);
    FillTilemapRange(target_021a0b48, 0);
    FillTilemapRange(target_021a0b5c, 0);
    if (W(0x24c8) != 0) {
        FreeHeapLocked(W(0x24c8));
        W(0x24c8) = 0;
    }
    if (W(0x24cc) != 0) {
        FreeHeapLocked(W(0x24cc));
        W(0x24cc) = 0;
    }
    W(0x24c8) = LoadAndRegisterPaletteFile(P(0x24d0), target_02206cf8, 1);
    W(0x24cc) = LoadAndRegisterTextureFile(P(0x24d4), target_02206d04, 1);
    LoadTwoResources(target_02206d10);
    LoadCanvasCharFileWithFormat(P(0x24d8), target_02206d1c, 0, 0);
    LoadCanvasCharFileWithFormat(P(0x25a0), target_02206d30, 0, 1);
    LoadScreenTilemap(P(0x25f0), target_02206d48, 0, 0);
    LoadScreenTilemap(P(0x2604), target_02206d5c, 0, 0);
    LoadScreenTilemap(P(0x2618), target_02206d70, 0, 0);
    LoadScreenTilemap(P(0x262c), target_02206d84, 0, 0);
    LoadScreenTilemap(P(0x2640), target_02206d98, 0, 0);
    LoadBgPaletteSlot(0x25, 0);

    LOAD_ANIM(0x2678, 0x2750, target_02205da4, 0xa);
    LOAD_ANIM(0x35b0, 0x3688, target_02206424, 0x22);
    LOAD_ANIM(0x6768, 0x6840, target_02206024, 0x10);
    LOAD_ANIM(0x7f40, 0x8018, target_02205be4, 7);
    LOAD_ANIM(0x8a28, 0x8b00, target_0220128c, 3);
    LOAD_ANIM(0x8f50, 0x9028, target_0220154c, 6);
    LOAD_ANIM(0x98c8, 0x99a0, StartTransferPromptFromContext, 1);
    LOAD_ANIM(0x9b10, 0x9be8, target_0220118c, 2);
    LOAD_ANIM(0x9ec8, 0x9fa0, target_0220120c, 2);
    LOAD_ANIM(0xa280, 0xa358, target_0220134c, 4);
    LOAD_ANIM(0xa918, 0xa9f0, target_0220144c, 4);
    LOAD_ANIM(0xf030, 0xf108, target_0220110c, 1);

    SetScrollXY(P(0x2750), 0x20);
    SetWidgetPositionX(P(0x28c0), 0x30);
    SetWidgetPositionX(P(0x2a30), 0x30);
    SetWidgetPositionY(P(0x2ba0), 0x20);
    SetWidgetPositionY(P(0x2d10), 0x20);
    SetWidgetPositionY(P(0x2e80), 0x20);
    SetWidgetPositionY(P(0x2ff0), 0x20);
    SetWidgetPositionX(P(0x3160), 0x30);
    SetControlOffsetYAndRefresh(P(0x32d0), 0x30);
    SetControlOffsetYAndRefresh(P(0x3440), 0x30);
    *(u8 **)P(0x67c0) = SUB38;
    SetControlVisibility(P(0x6768), 0);

    for (i = 0; i < 4; i++) {
        u8 *group = P(0xc490) + i * 0xd8;
        s32 o = i * 0x170;
        u8 *a;
        u8 *b;
        u8 *c;
        u8 *base;
        u8 *row;

        AttachChildToVector_02010eb0(P(0xc3b8), group);
        a = P(0xc7f0) + o;
        SetSpriteAnimParams(a, RES0, RES1, 0);
        b = P(0xcdb0) + o;
        SetSpriteAnimParams(b, RES0, RES1, 0);
        c = P(0xd370) + o;
        SetSpriteAnimParams(c, RES0, RES1, 0);
        H(o + 0xc95c) = 0x28;
        H(o + 0xcf1c) = 0x28;
        H(o + 0xd4dc) = 0x28;
        SetSpriteAnimationIndex(a + 0xc8, 0x3a);
        SetSpriteAnimationIndex(c + 0xc8, (s16)(i + 0xa5));
        H(o + 0xc804) = 5;
        H(o + 0xd384) = 5;
        AttachChildToVector_02010eb0(group, a);
        AttachChildToVector_02010eb0(group, b);
        AttachChildToVector_02010eb0(group, c);
        base = P(0xd930) + i * 0x5c0;
        row = s + i * 0x5c0;
        for (j = 0; j < 4; j++) {
            s32 q = j * 0x170;
            u8 *e = base + q;
            SetSpriteAnimParams(e, RES0, RES1, 0);
            *(u16 *)(row + q + 0xda9c) = 0x28;
            SetSpriteAnimationIndex(e + 0xc8, (s16)(j + 0x86));
            AttachChildToVector_02010eb0(group, e);
        }
    }

    H(0x8c64) = (u16)((H(0x8c64) & ~0xc00) | 0x400);
    g = target_02205524;
    W(0x8e54) = GW(g, 0x2e8);
    W(0x8e58) = GW(g, 0x2ec) - 0x70;
    W(0x8e6c) = GW(g, 0x2e0);
    W(0x8e70) = GW(g, 0x2e4) - 0x70;
    W(0x8e74) = GW(g, 0x2d8);
    W(0x8e78) = GW(g, 0x2dc) - 0x70;

    for (i = 0; i < 4; i++) {
        s32 o = i * 0x170;
        u8 *a = P(0xb3e8) + o;
        u8 *e;

        SetSpriteAnimParams(a, RES0, RES1, 0);
        SetSpriteAnimationIndex(a + 0xc8, (s16)(i + 0xa5));
        H(o + 0xb554) = 0x28;
        AttachChildToVector_02010eb0(P(0xafb0), P(0xb088) + i * 0xd8);
        AttachChildToVector_02010eb0(P(0xb088) + i * 0xd8, a);
        SetSpriteAnimParams(P(0xb9a8), RES0, RES1, 0);
        SetSpriteAnimationIndex(P(0xba70), 0x55);
        H(0xbb14) = 0x28;
        AttachChildToVector_02010eb0(P(0xafb0), P(0xb9a8));
        SetSpriteAnimParams(P(0xbb18), RES0, RES1, 0);
        SetSpriteAnimationIndex(P(0xbbe0), 0x3a);
        H(0xbc84) = 0x28;
        AttachChildToVector_02010eb0(P(0xafb0), P(0xbb18));
        e = P(0xbc88) + o;
        SetSpriteAnimParams(e, RES0, RES1, 0);
        SetSpriteAnimationIndex(e + 0xc8, (s16)(i + 0x7a));
        H(o + 0xbdf4) = 0x28;
        H(o + 0xbc9c) = (u16)(i * 0xb + 0x29);
        H(o + 0xbc9e) = 0x1a;
        AttachChildToVector_02010eb0(P(0xafb0), e);
    }

    *(u8 **)P(0xb008) = SUB38;
    g = target_02205524;
    W(0xb00c) = GW(g, 0x2d0);
    W(0xb010) = GW(g, 0x2d4) - 0x70;
    SetSpriteAnimParams(P(0xc248), RES0, RES1, 0);
    H(0xc3b4) = 0x28;
    H(0xc25c) = 0x38;
    H(0xc25e) = 7;
    AttachChildToVector_02010eb0(P(0xafb0), P(0xc248));

    for (i = 0; i < 2; i++) {
        u8 *e = P(0x9028) + (i + 1) * 0x170;
        UpdateAnimationTimer(e + 0x24);
        StartWidgetMotionDefault(e + 0x24, 0, -1, 0x48, 0, 4);
        StartWidgetMotionDefault(e + 0x24, 8, -1, 0, 0, 0);
    }

    SetEntryAnimation(P(0x9758), 0, target_021a2c24);
    *(u8 **)P(0x9b68) = SUB38;
    *(u8 **)P(0x9f20) = SUB38;
    *(u8 **)P(0xa2d8) = SUB38;
    *(u8 **)P(0xf830) = SUB38;
    B(0xf7f9) = (u8)((B(0xf7f9) & ~1) | 1);
    AttachChildToVector_02010eb0(P(0x38), P(0x7f40));
    AttachChildToVector_02010eb0(P(0x38), P(0x35b0));
    AttachChildToVector_02010eb0(P(0x38), P(0x2678));
    AttachChildToVector_02010eb0(P(0x38), P(0xafb0));
    AttachChildToVector_02010eb0(P(0x38), P(0x6768));
    AttachChildToVector_02010eb0(P(0x38), P(0x8a28));
    AttachChildToVector_02010eb0(P(0x38), P(0xc3b8));
    AttachChildToVector_02010eb0(P(0x38), P(0xf030));
    AttachChildToVector_02010eb0(P(0x38), P(0x8f50));
    AttachChildToVector_02010eb0(P(0x38), P(0x98c8));
    AttachChildToVector_02010eb0(P(0x38), P(0x9b10));
    AttachChildToVector_02010eb0(P(0x38), P(0x9ec8));
    AttachChildToVector_02010eb0(P(0x38), P(0xa280));
    AttachChildToVector_02010eb0(P(0x38), P(0xa918));
    AttachChildToVector_02010eb0(P(0x38), P(0xc84));
    AttachChildToVector_02010eb0(P(0x38), P(0xfbd8));
    AttachChildToVector_02010eb0(P(0x38), P(0x19c));
    AttachChildToVector_02010eb0(P(0x38), P(0xf278));
    AttachChildToVector_02010eb0(P(0x38), P(0xedc));
    AttachChildToVector_02010eb0(P(0x38), P(0xf3e8));
    AttachChildToVector_02010eb0(P(0x38), P(0xf7d8));
    AttachChildToVector_02010eb0(P(0x38), P(0xf8b4));

    if (CheckScriptSceneReady(P(0xf8b4)) != 0) {
        InitSceneScriptControls(s);
        HideControlAndRefresh(P(0xf3e8));
        *(u8 **)P(0xf440) = SUB38;
        SetSpriteAnimParams(P(0xf278), RES0, RES1, 0);
        VCALL(P(0xf278), 0x38)(P(0xf278), target_0220114c, SUB38);
        SetControlVisibility(P(0xf278), 0);
        B(0xf290) = 1;
        InitSceneScriptSpriteControl(P(0xf8b4), RES0, RES1, 0, 0x29);
        *(u8 **)P(0xf90c) = SUB38;
        *(u8 **)P(0xf9cc) = P(0xf7d8);
        *(u8 **)P(0xf9d0) = P(0xedc);
        *(u8 **)P(0xf9d4) = P(0xf278);
        *(u8 **)P(0xf9d8) = P(0xf3e8);
        *(u8 **)P(0xf9c8) = P(0x19c);
        *(u8 **)P(0xf9c4) = P(0x2604);
        H(0xf98c) = 0x200;
        g = target_02205524;
        W(0xfb94) = GW(g, 0x2c8);
        W(0xfb98) = GW(g, 0x2cc) - 0x70;
    }
    *(u8 **)P(0xfc30) = SUB38;
    B(0x1b204) = 1;
    InitializeNameKeyboardLayout(P(0xfbd8), 0x370, 9, 0x68, 0x34);
    InitSceneMessageWindow(s, 0);
    InitCanvasSurface(P(0x25c8), 0x18, 0x10);
    r = GetOffset100(target_021cb850);
    WritePackedTileRegion(P(0x25c8), r);
    InitPreviewDescriptor(P(0x1b224), P(0x25c8), 0x27, 2);
    ApplyTextFieldBuffer(P(0x95e8));
    UpdateEditorControlPair(s);
    SetSpriteAnimationIndex(P(0x9a68), target_021a2c68 == 0 ? 0x9e : 0x9f);
    SetObjectAnimationControlsVisibility_021ff690(s);
    if (target_021a2c68 == 0) {
        ResetTextEditorState(P(0xfbd8));
        r = ClearObjectNameEntry(target_021cb850, target_021a2c64);
        OpenTextInputEditorAlt(P(0xfbd8), r);
        RestoreGraphicsEditorPositions(s);
        EnableButtonAndRefresh(P(0xc84));
    } else if (target_021a2c68 == 1) {
        OpenObjectFrameEditor(s);
        RefreshObjectAnimationControls(s);
        SeekControlAnimationToEnd(P(0x28c0));
        SeekControlAnimationToEnd(P(0x2a30));
        SeekControlAnimationToEnd(P(0x2ba0));
        SeekControlAnimationToEnd(P(0x2d10));
        SeekControlAnimationToEnd(P(0x2e80));
        SeekControlAnimationToEnd(P(0x2ff0));
        SeekControlAnimationToEnd(P(0x3160));
        SeekControlAnimationToEnd(P(0x32d0));
        SeekControlAnimationToEnd(P(0x3440));
    }
    if (target_021a2c24 == 3) {
        VCALL(s, 0x40)(s);
        ResetGlobalMask1E8(s);
        SetAnimationCallback(P(0x99a0), 0, *(s32 *)target_020bfc00, *(s32 *)(target_020bfc00 + 4));
        SeekControlAnimationToEnd(P(0x99a0));
    }
    ShowControlWithParams(P(0xf7d8), 1, 0x10, 1, 1);
    W(0xf88c) = *(s32 *)target_020bfc00;
    W(0xf890) = *(s32 *)(target_020bfc00 + 4);
    r = GetMessageString(target_021a2760, 0xe0022);
    g = target_021cb850;
    g[0x34] = 0;
    flag = strcmp(g + 0x1c, r) == 0;
    CheckFileExistsWhenIdle(target_020ca010, flag ? 0x1b : 0x19);
    if (IsSceneEnabled() != 0) {
        StartScreenFadeOnce(target_020ca010, flag ? 0x10f : 0x164);
    }
}
