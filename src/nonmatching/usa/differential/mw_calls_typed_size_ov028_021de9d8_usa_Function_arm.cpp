/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AttachChildToVector_02010eb0 target_02010eb0
#define LoadBgPaletteSlot target_020085c0
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
#define LoadTwoResources target_0200136c
#define LoadFile target_02001304
#define NNS_G2dFontInitAuto target_02089fc4
#define LoadBackgroundDefault target_02007f08
#define LoadCharacterGraphicsFile target_020088e0
#define AllocateTileBuffer target_02008d08
#define LoadScreenTilemap target_02009380
#define LoadTileResourceAt target_02008fac
#define StartWidgetMotionDefault target_0200d75c
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimParams target_020118bc
#define ReleaseSceneBuffers target_021df180
#define InitializeScenePromptControls target_02035678
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define LoadSceneResourceDefault target_02007a58
#define LoadSceneCharResource target_0200aff0
#define InitCanvasSurface target_01ff82f0
#define ResetBackgroundLayers target_02009b20
#define ReloadBackgroundPalettes target_02009b8c
#define ConstructSceneControlBase target_02008c18
#define FillTileGrid target_020095d4
#define DestructImageBufferC target_02008c44
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define SetAnimationActive target_0200ee2c
#define SeekControlAnimationToEnd target_0200e360
#define SetRecordLabelsAndPalettes target_021df664
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define UpdateTransferCountDisplay target_021df880
#define SetControlOffsetYAndRefreshAlt target_0200f888
#define SetWidgetOffsetX target_0200f828
#define SetAllListWidgetsEnabled target_021df840
#define DrawRecordSlotPreview target_021df540
#define NextMicrogameRandomValue target_01ff8024
#define CheckFileExistsWhenIdle target_0200604c
#define IsSceneEnabled target_02039dbc
#define ApplySpriteIfEnabled target_02005b84
#define ActivateButtonAndResetCursorH target_021dfed0
#define ResetObjectAndPlaySound_B target_021dfee8
#define OpenProfileEntryScreen target_021dff2c
#define SelectEntryAndPlaySound target_021dff60
#define AnimateSoundSlotSelection target_021dff6c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef void (*VFn)(void *, void *, void *);

extern "C" {
void ReleaseSceneBuffers(u8 *);
void InitializeScenePromptControls(u8 *);
void LoadTwoResources(void *);
void *LoadFile(void *, s32);
void NNS_G2dFontInitAuto(void *, void *);
void DestructSceneBase(void *);
void ApplyDisplaySettings(void *);
void LoadBackgroundDefault(void *, s32, void *, s32);
void LoadSceneResourceDefault(void *, void *, s32);
void LoadCharacterGraphicsFile(s32, void *, s32, s32);
void LoadSceneCharResource(s32, void *, s32, s32);
void InitCanvasSurface(void *, s32, s32);
void ResetBackgroundLayers(void *);
void AllocateTileBuffer(void *, s32);
void ReloadBackgroundPalettes(void *);
void ConstructSceneControlBase(void *);
void LoadScreenTilemap(void *, void *, s32, s32);
void FillTileGrid(void *, s32);
void LoadTileResourceAt(void *, s32, void *);
void DestructImageBufferC(void *);
s32 LoadAndRegisterPaletteFile(void *, void *, s32);
s32 LoadAndRegisterTextureFile(void *, void *, s32);
void LoadBgPaletteSlot(s32, s32);
void AttachChildToVector_02010eb0(void *, void *);
void UpdateAnimationTimer(void *);
void StartWidgetMotionDefault(void *, s32, s32, s32, s32, s32);
void StartWidgetMotion(void *, s32, s32, s32, s32, s32, s32);
void SetAnimationActive(void *, s32);
void SeekControlAnimationToEnd(void *);
void SetRecordLabelsAndPalettes(u8 *);
void AttachSpriteWidgetToVector(void *, void *, void *, s32, void *, s32, s32, s32);
void SetSpriteAnimParams(void *, s32, s32, s32);
void SetSpriteAnimationIndex(void *, s32);
void SetControlVisibility(void *, s32);
void UpdateTransferCountDisplay(u8 *);
void SetControlOffsetYAndRefreshAlt(void *, s32);
void SetWidgetOffsetX(void *, s32);
void SetAllListWidgetsEnabled(u8 *, s32);
void DrawRecordSlotPreview(u8 *);
u32 NextMicrogameRandomValue(void *);
void CheckFileExistsWhenIdle(void *, s32);
s32 IsSceneEnabled(void);
void ApplySpriteIfEnabled(void *, u16);

extern u8 target_021cad24[];
extern u8 target_021dfea0[];
extern u8 target_021dfea8[];
extern u8 target_021dfebc[];
extern u8 target_020c94f4[];
extern u8 ActivateButtonAndResetCursorH[];
extern u8 target_021a0a6c[];
extern u8 target_021dfedc[];
extern u8 ResetObjectAndPlaySound_B[];
extern u8 target_021dfef4[];
extern u8 target_021dff08[];
extern u8 target_021dff18[];
extern u8 OpenProfileEntryScreen[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b48[];
extern u8 target_021a0af8[];
extern u8 target_021dff3c[];
extern u8 target_021dff4c[];
extern u8 SelectEntryAndPlaySound[];
extern u8 AnimateSoundSlotSelection[];
extern s32 target_021dfa68[];
extern u8 target_021df99c[];
extern u8 target_021dfb20[];
extern u8 target_021dfae0[];
extern u8 target_021df95c[];
extern u8 target_01ffe200[];
extern u8 target_020ca010[];
extern u16 target_021df94c[];
}

#define W(o) (*(s32 *)(p + (o)))
#define H(o) (*(u16 *)(p + (o)))
#define G(o) (*(s32 *)(target_020c94f4 + (o)))
#define BASE38 ((void *)(p != 0 ? p + 0x38 : p))
#define VCALL(obj, a, b) ((*(VFn *)(*(u8 **)(obj) + 0x38))((obj), (a), (b)))

extern "C" void ov028_021de9d8_usa_Function(u8 *p)
{
    u8 buf[0x14];
    void *r;
    u8 *q;

    ReleaseSceneBuffers(p);
    InitializeScenePromptControls(p);
    W(0x3244) = *(s32 *)(target_021cad24 + 0xb2c);
    LoadTwoResources(target_021dfea0);
    r = LoadFile(target_021dfea8, 0);
    *(void **)(p + 0x3248) = r;
    NNS_G2dFontInitAuto(p + 0x324c, r);
    r = LoadFile(target_021dfebc, 0);
    *(void **)(p + 0x3254) = r;
    NNS_G2dFontInitAuto(p + 0x3258, r);

    DestructSceneBase(target_020c94f4);
    G(0x130) = 0;
    G(0x138) = 0x14;
    G(0x6c) = 1;
    G(0x170) = 3;
    G(0x188) = 5;
    G(0x15c) = 2;
    G(0x4) = 0;
    G(0x10) = 0x1d;
    G(0x64) = 3;
    G(0x6c) = 0;
    G(0x70) = 2;
    G(0x48) = 3;
    G(0x60) = 5;
    G(0x34) = 2;
    ApplyDisplaySettings(target_020c94f4);

    LoadTwoResources(ActivateButtonAndResetCursorH);
    LoadBackgroundDefault(target_021a0a6c, 0x34, target_021dfedc, 0);
    LoadBackgroundDefault(target_021a0a6c, 0x38, ResetObjectAndPlaySound_B, 0);
    LoadSceneResourceDefault(p + 0x2514, target_021dfef4, 0);
    LoadCharacterGraphicsFile(0x34, target_021dff08, 0, 1);
    LoadCharacterGraphicsFile(0x36, target_021dff18, 0, 1);
    LoadSceneCharResource(0x30, OpenProfileEntryScreen, 0, 1);
    InitCanvasSurface(p + 0x24d8, 0x18, 0x10);
    H(0x24ec) = 0;
    ResetBackgroundLayers(target_021a0ad0);
    AllocateTileBuffer(target_021a0b48, 2);
    AllocateTileBuffer(target_021a0af8, 2);
    ReloadBackgroundPalettes(target_021a0ad0);
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x88] = 1;
    target_021a0ad0[0x9c] = 1;
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x38] = 1;
    target_021a0ad0[0x4c] = 1;

    ConstructSceneControlBase(buf);
    LoadScreenTilemap(buf, target_021dff3c, 0, 0);
    FillTileGrid(buf, 3);
    LoadTileResourceAt(target_021a0b48, 0, buf);
    LoadTileResourceAt(target_021a0af8, 0, buf);
    LoadScreenTilemap(p + 0x2500, target_021dff4c, 0, 0);
    DestructImageBufferC(buf);

    W(0x24c8) = LoadAndRegisterPaletteFile(p + 0x24d0, SelectEntryAndPlaySound, 0);
    W(0x24cc) = LoadAndRegisterTextureFile(p + 0x24d4, AnimateSoundSlotSelection, 0);

    LoadBgPaletteSlot(0x14, 0);
    LoadBgPaletteSlot(0x15, 0);
    LoadBgPaletteSlot(0x16, 0);
    LoadBgPaletteSlot(0x17, 0);
    LoadBgPaletteSlot(0x24, 0);
    LoadBgPaletteSlot(0x25, 0);
    LoadBgPaletteSlot(0x26, 0);
    LoadBgPaletteSlot(0x27, 0);

    *(void **)(p + 0x2f20) = BASE38;
    AttachChildToVector_02010eb0(p + 0x2ec8, p + 0x2fa0);
    AttachChildToVector_02010eb0(p + 0x2ec8, p + 0x307c);
    UpdateAnimationTimer(p + 0x2eec);
    StartWidgetMotionDefault(p + 0x2eec, 0, -1, 0, 0, 1);
    StartWidgetMotionDefault(p + 0x2eec, 0xc, -1, 0, 0xc0, 0);
    SetAnimationActive(p + 0x2ec8, 0);
    SeekControlAnimationToEnd(p + 0x2ec8);

    W(0x2f24) = target_021dfa68[0x18 / 4];
    W(0x2f28) = target_021dfa68[0x1c / 4] - 0x70;
    W(0x2f7c) = target_021dfa68[0x28 / 4];
    W(0x2f80) = target_021dfa68[0x2c / 4] - 0x70;
    W(0x2f74) = target_021dfa68[0x38 / 4];
    W(0x2f78) = target_021dfa68[0x3c / 4] - 0x70;

    SetRecordLabelsAndPalettes(p);
    AttachSpriteWidgetToVector(p + 0x2520, p + 0x25f8, target_021df99c, 1, BASE38, W(0x24d0), W(0x24d4), 0);
    *(void **)(p + 0x2578) = BASE38;
    q = p + 0x2520;
    UpdateAnimationTimer(q + 0x24);
    StartWidgetMotion(q + 0x24, 0, -1, 0, 0, 0, 0);
    StartWidgetMotion(q + 0x24, 8, -1, 0, 0, 0, 1);
    AttachChildToVector_02010eb0(p + 0x2ec8, p + 0x2520);
    SetSpriteAnimParams(p + 0x2d58, W(0x24d0), W(0x24d4), 0);
    H(0x2ec4) = 0x28;
    SetSpriteAnimationIndex(p + 0x2e20, 0x11);
    H(0x2ebc) &= ~0xc00;
    H(0x2d6c) = 0xf4;
    H(0x2d6e) = 0xc;
    SetControlVisibility(p + 0x2d58, 0);
    UpdateTransferCountDisplay(p);

    AttachSpriteWidgetToVector(p + 0x2768, p + 0x2840, target_021dfb20, 2, BASE38, W(0x24d0), W(0x24d4), 0);
    *(void **)(p + 0x27c0) = BASE38;
    SetControlOffsetYAndRefreshAlt(p + 0x2840, 0x30);
    SetWidgetOffsetX(p + 0x29b0, 0x30);
    SetAllListWidgetsEnabled(p, 0);
    VCALL(p + 0x2b20, target_021dfae0, BASE38);

    W(0x2b7c) = target_021dfa68[0x30 / 4];
    W(0x2b80) = target_021dfa68[0x34 / 4] - 0x70;
    UpdateAnimationTimer(p + 0x2b44);
    StartWidgetMotion(p + 0x2b44, 0, -1, 0, 0, 0, 0);
    StartWidgetMotion(p + 0x2b44, 8, -1, 0, 0, 0, 1);
    SetSpriteAnimParams(p + 0x2be8, W(0x24d0), W(0x24d4), 0);
    VCALL(p + 0x2be8, target_021df95c, BASE38);

    AttachChildToVector_02010eb0(p + 0x38, p + 0x2ec8);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x2b20);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x2768);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x2be8);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x2d58);
    AttachChildToVector_02010eb0(p + 0x38, p + 0x3158);

    *(void **)(p + 0x31b0) = BASE38;
    p[0x3179] = (p[0x3179] & ~1) | 1;
    DrawRecordSlotPreview(p);
    W(0x3260) = NextMicrogameRandomValue(target_01ffe200) & 3;
    CheckFileExistsWhenIdle(target_020ca010, 0x3c);
    if (IsSceneEnabled() != 0)
        ApplySpriteIfEnabled(p + 0x3264, target_021df94c[W(0x3260)]);
}
