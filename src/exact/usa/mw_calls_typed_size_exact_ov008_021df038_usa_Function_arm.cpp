/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitNameEntryScene ov008_021df038_usa_Function
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetControlVisibility target_0200ea20
#define LoadScreenTilemap target_02009380
#define AttachSpriteWidgetToVector target_020114b0
#define SetEntryAnimation target_02011960
#define StartWidgetMotionDefault target_0200d75c
#define SetWidgetPositionX target_0200f5e0
#define GetMessageString target_0200c3cc
#define DrawRecordSlotTextAlt target_021e2b20
#define SetWidgetPositionY target_0200f610
#define LoadMessageBank target_0200c2e0
#define LoadTwoResources target_0200136c
#define LoadBackgroundDefault target_02007f08
#define FreeHeapLocked target_0200274c
#define SetControlOffsetYAndRefresh target_0200f67c
#define MoveControlToControl target_0200ef78
#define StartAnimationSimple target_0200d730
#define ReleaseSceneResources_021dfc30 target_021dfc30
#define InitializeScenePromptControls target_02035678
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define LoadCharacterGraphicsFile target_020088e0
#define LoadSceneCharResource target_0200aff0
#define ResetBackgroundLayers target_02009b20
#define AllocateTileBuffer target_02008d08
#define ReloadBackgroundPalettes target_02009b8c
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define LoadCanvasCharFileWithFormat target_01ff8540
#define StartSlideInDiagonal target_0200f640
#define IsStorageFlag2Clear target_02039df4
#define StartSlideInFromLeft target_0200f3b4
#define SetSpriteAnimParams target_020118bc
#define ShowControlWithParams target_02012198
#define InitializeNameKeyboardLayout target_0203ac8c
#define InitCanvasSurface target_01ff82f0
#define OpenCategorySelectionScreen target_021dfd6c
#define OpenSceneModePrompt_021e63e0 target_021e63e0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" {
void ReleaseSceneResources_021dfc30(u8 *);
void InitializeScenePromptControls(u8 *);
void LoadMessageBank(u8 *, s32);
void DestructSceneBase(u8 *);
void ApplyDisplaySettings(u8 *);
void LoadTwoResources(u8 *);
void LoadBackgroundDefault(u8 *, s32, u8 *, s32);
void LoadCharacterGraphicsFile(s32, u8 *, s32, s32);
void LoadSceneCharResource(s32, u8 *, s32, s32);
void ResetBackgroundLayers(u8 *);
void AllocateTileBuffer(u8 *, s32);
void ReloadBackgroundPalettes(u8 *);
void LoadScreenTilemap(u8 *, u8 *, s32, s32);
void FreeHeapLocked(void *);
void *LoadAndRegisterPaletteFile(u8 *, u8 *, s32);
void *LoadAndRegisterTextureFile(u8 *, u8 *, s32);
void LoadCanvasCharFileWithFormat(u8 *, u8 *, s32, s32);
void AttachSpriteWidgetToVector(u8 *, u8 *, u8 *, s32, u8 *, s32, s32, s32);
void StartSlideInDiagonal(u8 *, s32);
void SetWidgetPositionX(u8 *, s32);
void SetControlOffsetYAndRefresh(u8 *, s32);
void SetWidgetPositionY(u8 *, s32);
void MoveControlToControl(u8 *, u8 *);
s32 IsStorageFlag2Clear(void);
void SetEntryAnimation(u8 *, s32, s32);
struct Bit0_ { u8 b0 : 1; };
struct Bit7_ { u8 lo : 7; u8 b7 : 1; };
union Rec_ { struct { s32 f, adj; }; s32 w[2]; };
void StartSlideInFromLeft(u8 *, s32, s32, u8 *, unsigned long long);
void SetSpriteAnimParams(u8 *, s32, s32, s32);
void SetControlVisibility(u8 *, s32);
void AttachChildToVector_02010eb0(u8 *, u8 *);
void ShowControlWithParams(u8 *, s32, s32, s32, s32);
void InitializeNameKeyboardLayout(u8 *, s32, s32, s32, s32);
s32 GetMessageString(u8 *, s32);
void DrawRecordSlotTextAlt(u8 *, u8 *, s32);
void StartWidgetMotionDefault(u8 *, s32, s32, s32, s32, s32);
void StartAnimationSimple(u8 *, s32, s32);
void InitCanvasSurface(u8 *, s32, s32);
void OpenCategorySelectionScreen(u8 *);

extern u8 target_021a2760[];
extern u8 target_020c94f4[];
extern u8 target_021e63a4[];
extern u8 target_021a0a6c[];
extern u8 target_021e63b0[];
extern u8 target_021e63c0[];
extern u8 target_021e63d0[];
extern u8 OpenSceneModePrompt_021e63e0[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b34[];
extern u8 target_021e63f0[];
extern u8 target_021a0b20[];
extern u8 target_021e6400[];
extern u8 target_021a0b48[];
extern u8 target_021e6410[];
extern u8 target_021e6420[];
extern u8 target_021e6434[];
extern u8 target_021e6448[];
extern u8 target_021e6458[];
extern u8 target_021e6468[];
extern u8 target_021e6474[];
extern u8 target_021e6488[];
extern u8 target_021e649c[];
extern u8 target_021e64b0[];
extern u8 target_021e5da4[];
extern u8 target_021e6064[];
extern u8 target_021e5c64[];
extern u8 target_021e5b64[];
extern u8 target_021e39c8[];
extern u8 target_021e3e48[];
extern u8 target_021e46c8[];
extern u8 target_021e37c8[];
extern Rec_ target_020bfc00;
extern s32 target_021a2c34;
struct G5540_ { u8 pad[0x178]; Rec_ rec; };
extern G5540_ target_021e5540;
extern s32 target_021a2bec;
struct G2d24_ { u8 pad[0x6b6]; u8 f6b6, f6b7, f6b8; };
extern G2d24_ target_021a2d24;
}

#define W(o) (*(s32 *)(a + (o)))
struct Base0_{u8 b[0x38];};struct Base1_{u8 c;};struct Derived_:Base0_,Base1_{};
#define P38(a) ((u8 *)static_cast<Base1_ *>((Derived_ *)(a)))

extern "C" void InitNameEntryScene(u8 *a)
{
    ReleaseSceneResources_021dfc30(a);
    InitializeScenePromptControls(a);
    LoadMessageBank(target_021a2760, 3);
    LoadMessageBank(target_021a2760, 4);
    DestructSceneBase(target_020c94f4);
    *(s32 *)(target_020c94f4 + 0x10) = 0x11;
    *(s32 *)(target_020c94f4 + 0x138) = 0x17;
    *(s32 *)(target_020c94f4 + 0x14c) = 1;
    *(s32 *)(target_020c94f4 + 0x158) = 1;
    *(s32 *)(target_020c94f4 + 0x170) = 1;
    *(s32 *)(target_020c94f4 + 0x18c) = 2;
    *(s32 *)(target_020c94f4 + 0x190) = 1;
    *(s32 *)(target_020c94f4 + 0x194) = 0;
    ApplyDisplaySettings(target_020c94f4);
    LoadTwoResources(target_021e63a4);
    LoadBackgroundDefault(target_021a0a6c, 0x34, target_021e63b0, 0);
    LoadBackgroundDefault(target_021a0a6c, 0x38, target_021e63c0, 0);
    LoadCharacterGraphicsFile(0x34, target_021e63d0, 0, 1);
    LoadSceneCharResource(0x30, OpenSceneModePrompt_021e63e0, 0, 1);
    ResetBackgroundLayers(target_021a0ad0);
    AllocateTileBuffer(target_021a0b34, 3);
    ReloadBackgroundPalettes(target_021a0ad0);
    LoadScreenTilemap(target_021a0ad0, target_021e63f0, 0, 0);
    LoadScreenTilemap(target_021a0b20, target_021e6400, 0, 0);
    LoadScreenTilemap(target_021a0b48, target_021e6410, 0, 0);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x74] = 1;
    target_021a0ad0[0x88] = 1;
    LoadScreenTilemap(a + 0x225f0, target_021e6420, 0, 0);
    LoadScreenTilemap(a + 0x22640, target_021e6434, 0, 0);
    if (W(0x224c8) != 0) {
        FreeHeapLocked((void *)W(0x224c8));
        W(0x224c8) = 0;
    }
    if (W(0x224cc) != 0) {
        FreeHeapLocked((void *)W(0x224cc));
        W(0x224cc) = 0;
    }
    W(0x224c8) = (s32)LoadAndRegisterPaletteFile(a + 0x224d0, target_021e6448, 1);
    W(0x224cc) = (s32)LoadAndRegisterTextureFile(a + 0x224d4, target_021e6458, 1);
    LoadTwoResources(target_021e6468);
    LoadCanvasCharFileWithFormat(a + 0x22528, target_021e6474, 0, 0);
    LoadScreenTilemap(a + 0x22604, target_021e6488, 0, 0);
    LoadScreenTilemap(a + 0x22618, target_021e649c, 0, 0);
    LoadScreenTilemap(a + 0x2262c, target_021e64b0, 0, 0);

    AttachSpriteWidgetToVector(a + 0x2266c, a + 0x22744, target_021e5da4, 0xb, P38(a), W(0x224d0), W(0x224d4), 0);
    AttachSpriteWidgetToVector(a + 0x24a9c, a + 0x237ec, target_021e6064, 0xd, P38(a), W(0x224d0), W(0x224d4), 0);
    AttachSpriteWidgetToVector(a + 0x252a4, a + 0x24b74, target_021e5c64, 5, P38(a), W(0x224d0), W(0x224d4), 0);
    AttachSpriteWidgetToVector(a + 0x2593c, a + 0x2537c, target_021e5b64, 4, P38(a), W(0x224d0), W(0x224d4), 0);
    AttachSpriteWidgetToVector(a + 0x273f4, a + 0x25a14, target_021e39c8, 0x12, P38(a), W(0x224d0), W(0x224d4), 0);
    AttachSpriteWidgetToVector(a + 0x2a5ac, a + 0x274cc, target_021e3e48, 0x22, P38(a), W(0x224d0), W(0x224d4), 0);
    AttachSpriteWidgetToVector(a + 0x2eb84, a + 0x2a684, target_021e46c8, 0x30, P38(a), W(0x224d0), W(0x224d4), 0);
    AttachSpriteWidgetToVector(a + 0x2f7dc, a + 0x2ec5c, target_021e37c8, 8, P38(a), W(0x224d0), W(0x224d4), 0);

    StartSlideInDiagonal(a + 0x237ec, 0x20);
    SetWidgetPositionX(a + 0x2395c, 0x30);
    SetControlOffsetYAndRefresh(a + 0x23acc, 0x30);
    SetWidgetPositionX(a + 0x23c3c, 0x30);
    SetWidgetPositionX(a + 0x23dac, 0x30);
    SetWidgetPositionY(a + 0x23f1c, 0x20);
    SetWidgetPositionY(a + 0x2408c, 0x20);
    SetWidgetPositionY(a + 0x241fc, 0x20);
    SetControlOffsetYAndRefresh(a + 0x247bc, 0x30);
    SetWidgetPositionX(a + 0x2492c, 0x30);

    *(u8 **)(a + 0x24af4) = P38(a);
    *(Rec_ *)(a + 0x24af8) = target_020bfc00;
    MoveControlToControl(a + 0x22b94, a + 0x22744 + target_021a2c34 * 0x170);
    SetEntryAnimation(a + 0x232c4, 0, IsStorageFlag2Clear());
    {
        Rec_ r = target_021e5540.rec;
        r.adj -= 0x70;
        Rec_ *rp = &r;
        StartSlideInFromLeft(a + 0x2464c, 0x48, 8, P38(a), *(unsigned long long *)rp);
    }
    MoveControlToControl(a + 0x24e54, a + 0x24b74 + target_021a2bec * 0x170);
    SetSpriteAnimParams(a + 0x2f8b4, W(0x224d0), W(0x224d4), 0);
    *(u16 *)(a + 0x2f8c8) = 0x80;
    *(u16 *)(a + 0x2f8ca) = 0x6c;
    *(u8 **)(a + 0x2f90c) = P38(a);
    SetControlVisibility(a + 0x2f8b4, 0);
    *(u8 **)(a + 0x2fa9c) = P38(a);
    ((Bit0_ *)(a + 0x2fa65))->b0 = 1;

    AttachChildToVector_02010eb0(a + 0x38, a + 0x2266c);
    AttachChildToVector_02010eb0(a + 0x38, a + 0x23714);
    AttachChildToVector_02010eb0(a + 0x38, a + 0x24a9c);
    AttachChildToVector_02010eb0(a + 0x38, a + 0x252a4);
    AttachChildToVector_02010eb0(a + 0x38, a + 0x2593c);
    AttachChildToVector_02010eb0(a + 0x38, a + 0x273f4);
    AttachChildToVector_02010eb0(a + 0x38, a + 0x2a5ac);
    AttachChildToVector_02010eb0(a + 0x38, a + 0x2eb84);
    AttachChildToVector_02010eb0(a + 0x38, a + 0x2f7dc);
    AttachChildToVector_02010eb0(a + 0x38, a + 0x2f8b4);
    AttachChildToVector_02010eb0(a + 0x38, a + 0xc84);
    AttachChildToVector_02010eb0(a + 0x38, a + 0x2fb50);
    AttachChildToVector_02010eb0(a + 0x38, a + 0x19c);
    AttachChildToVector_02010eb0(a + 0x38, a + 0x2fa44);

    SetControlVisibility(a + 0x2266c, 1);
    SetControlVisibility(a + 0x23714, 0);
    SetControlVisibility(a + 0x24a9c, 0);
    SetControlVisibility(a + 0x252a4, 0);
    SetControlVisibility(a + 0x2593c, 0);
    SetControlVisibility(a + 0x273f4, 0);
    SetControlVisibility(a + 0x2a5ac, 0);
    SetControlVisibility(a + 0x2eb84, 0);
    SetControlVisibility(a + 0x2f7dc, 0);
    ShowControlWithParams(a + 0x2fa44, 1, 0x10, 1, 1);
    *(Rec_ *)(a + 0x2faf8) = target_020bfc00;
    InitializeNameKeyboardLayout(a + 0x2fb50, 0x370, 0xc, 0x68, 0x34);
    *(u8 **)(a + 0x2fba8) = P38(a);
    SetControlVisibility(a + 0x2fb50, 0);
    a[0x3b176] = 0;

    SetEntryAnimation(a + 0x22744, 1, 0);
    DrawRecordSlotTextAlt(a, a + 0x22744, GetMessageString(target_021a2760, 0x30015));
    SetEntryAnimation(a + 0x22744, 0, 0);
    SetEntryAnimation(a + 0x22a24, 0, 0);
    SetEntryAnimation(a + 0x228b4, 0, 0);

    StartWidgetMotionDefault(a + 0x22d28, 0, -1, 0, -0x2d, 5);
    StartWidgetMotionDefault(a + 0x22d28, 0xf, -1, 0, 0, 5);
    StartWidgetMotionDefault(a + 0x22e98, 0, -1, -0x50, 0, 7);
    StartWidgetMotionDefault(a + 0x22e98, 0xf, -1, 0, 0, 7);
    StartWidgetMotionDefault(a + 0x23008, 0, -1, 0x50, 0, 7);
    StartWidgetMotionDefault(a + 0x23008, 0xf, -1, 0, 0, 7);
    StartAnimationSimple(a + 0x23178, 0, -1);
    StartAnimationSimple(a + 0x23178, 0x51, 0xe0);

    DrawRecordSlotTextAlt(a, a + 0x22744, GetMessageString(target_021a2760, 0x30012));
    DrawRecordSlotTextAlt(a, a + 0x22a24, GetMessageString(target_021a2760, 0x30013));
    DrawRecordSlotTextAlt(a, a + 0x228b4, GetMessageString(target_021a2760, 0x30014));

    G2d24_ *g = (G2d24_ *)((u8 *)&target_021a2d24 + 0);
    SetEntryAnimation(a + 0x22744, g->f6b6 == 0, 0);
    SetEntryAnimation(a + 0x228b4, g->f6b7 == 0, 0);
    SetEntryAnimation(a + 0x22a24, g->f6b8 == 0, 0);
    ((Bit7_ *)(a + 0x22764))->b7 = g->f6b6 == 0;
    ((Bit7_ *)(a + 0x228d4))->b7 = g->f6b7 == 0;
    ((Bit7_ *)(a + 0x22a44))->b7 = g->f6b8 == 0;

    for (s32 i = 0; i < 4; i++)
        InitCanvasSurface(a + 0x22550 + i * 0x28, 0xc, 8);
    OpenCategorySelectionScreen(a);
}
