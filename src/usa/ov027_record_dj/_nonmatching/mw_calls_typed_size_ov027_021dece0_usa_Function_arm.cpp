/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpRecordDj ov027_021dece0_usa_Function
#define AddDisplayChild target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define FillTilemapRange target_02008e20
#define SetControlVisibility target_0200ea20
#define gBgLayers target_021a0ad0
#define GetPaletteIndexForTarget target_02007eb0
#define LoadPaletteFile target_02007a58
#define ClearVramTile target_020085c0
#define SetEntryAnimation target_02011960
#define SetSpriteAnimationIndex target_0200aa2c
#define gPalettes target_021a0a6c
#define gNoCallback target_020bfc00
#define NNS_G2dTextCanvasInit target_0203734c
#define DrawOrientedText target_020175e4
#define gScreens target_020c94f4
#define LoadCharacterGraphicsFile target_020088e0
#define LoadObjCharFile target_0200aff0
#define LoadScreenTilemap target_02009380
#define GetSpriteTileNumber target_0200aa84
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define str_RPlayB_NCLR target_021e3bf4
#define str_RPlayO_NCLR target_021e3c00
#define str_RPlayB_NCGR_P target_021e3c0c
#define str_RPlayO_NCGR_P target_021e3c1c
#define gSubBg1 target_021a0b34
#define gFont target_021a0a38
#define DestroySceneBuffers target_021df880
#define InitializeScenePromptControls target_02035678
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define SetRomDirectory target_0200136c
#define ResetBackgroundLayers target_02009b20
#define SetTilemapFormatAndSize target_02008ddc
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define DrawSpriteText_0203753c target_0203753c
#define FormatCaseBrand target_02042e48
#define GetGraphicsTileBase target_02008ac0
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define GetBackgroundMapAddress target_02009d54
#define NNS_G2dMapScrToCharText target_0208b14c
#define FormatTwoLineText target_0202d44c
#define InitTempoTiming target_020346e8
#define HighlightRecordDjPattern target_021e1204
#define ShowRecordDjPitch target_021e1310
#define FinishSpriteImageAnimation target_0200ac00
#define UpdateSpriteImageMatrix target_0200a90c
#define GetTransferWorkerHolder target_020263a8
#define GetTransferHolder target_020263b8
#define Transfer_GetLinkLevel target_0202645c
#define StartDisplayFade target_02012198
#define str_Menu_RPlay target_021e3be8
#define gMainBg1 target_021a0ae4
#define str_RPlayDJ1_NSCR target_021e3c2c
#define str_RPlayDJ0_NSCR target_021e3c3c
#define str_RPlay_NCER target_021e3c4c
#define str_RPlay_NANR target_021e3c58
#define gRecordDjExitLayout target_021e23a8
#define gRecordDjControlLayout target_021e3368
#define gRecordDjPatternLayout target_021e2d68
#define gRecordDjTrackLayout target_021e26e8
#define gRecordDjEffectLayout target_021e2828
#define gRecordDjPadLayout target_021e2968
#define gRecordDjSpeakerLayout target_021e14b4
#define gRecordDjMeterLayout target_021e16f4
#define gRecordDjCardLayout target_021e1534
#define gSaveWriteRecord target_021cb850
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

struct BgSetup {
    u8 pad[0x14];
    void (**vt)(BgSetup *, int);
};

struct Slot {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4(int);
};

extern "C" {
void DestroySceneBuffers(u8 *);
void InitializeScenePromptControls(u8 *);
void ResetScreenSettings(u8 *);
void ApplyDisplaySettings(u8 *);
void SetRomDirectory(u8 *);
int GetPaletteIndexForTarget(int);
void LoadPaletteFile(u8 *, u8 *, int);
void LoadCharacterGraphicsFile(int, u8 *, int, int);
void LoadObjCharFile(int, u8 *, int, int);
void ResetBackgroundLayers(u8 *);
void SetTilemapFormatAndSize(u8 *, int, int);
void FillTilemapRange(u8 *, int);
void LoadScreenTilemap(u8 *, u8 *, int, int);
u32 LoadCellBankFile(u8 *, u8 *, int);
u32 LoadAnimationBankFile(u8 *, u8 *, int);
void ClearVramTile(int, int);
void AttachSpriteWidgetToVector(u8 *, u8 *, u8 *, int, u8 *, u32, u32, int);
void AddDisplayChild(u8 *, u8 *);
void DrawSpriteText_0203753c(u8 *, u8 *, int);
int GetSpriteTileNumber(u8 *);
void NNS_G2dCharCanvasInitForOBJ1D(void *, u32, int, int, int);
void NNS_G2dTextCanvasInit(void *, void *, u8 *, int, int);
void DrawOrientedText(void *, int, int, int, int, void *);
void SetEntryAnimation(u8 *, int, int);
void FormatCaseBrand(void *, u8 *, int);
void SetControlVisibility(u8 *, int);
int GetGraphicsTileBase(int);
void NNS_G2dCharCanvasInitForBG(void *, int, int, int, int);
int GetBackgroundMapAddress(int);
void NNS_G2dMapScrToCharText(int, int, int, int, int, int, int, int);
void FormatTwoLineText(s8 *, void *);
void InitTempoTiming(u8 *, int);
void SetSpriteAnimationIndex(u8 *, s16);
void HighlightRecordDjPattern(u8 *);
void ShowRecordDjPitch(u8 *);
void FinishSpriteImageAnimation(u8 *);
void UpdateSpriteImageMatrix(u8 *);
int GetTransferWorkerHolder(void);
void *GetTransferHolder(void);
int Transfer_GetLinkLevel(void *);
void StartDisplayFade(u8 *, int, int, int, int);

extern u8 gScreens[];
extern u8 str_Menu_RPlay[];
extern u8 gPalettes[];
extern u8 str_RPlayB_NCLR[];
extern u8 str_RPlayO_NCLR[];
extern u8 str_RPlayB_NCGR_P[];
extern u8 str_RPlayO_NCGR_P[];
extern u8 gBgLayers[];
extern u8 gSubBg1[];
extern u8 gMainBg1[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b48[];
extern u8 str_RPlayDJ1_NSCR[];
extern u8 str_RPlayDJ0_NSCR[];
extern u8 str_RPlay_NCER[];
extern u8 str_RPlay_NANR[];
extern u8 gRecordDjExitLayout[];
extern u8 gRecordDjControlLayout[];
extern u8 gRecordDjPatternLayout[];
extern u8 gRecordDjTrackLayout[];
extern u8 gRecordDjEffectLayout[];
extern u8 gRecordDjPadLayout[];
extern u8 gRecordDjSpeakerLayout[];
extern u8 gRecordDjMeterLayout[];
extern u8 gRecordDjCardLayout[];
extern u8 *gSaveWriteRecord;
extern u8 gFont[];
extern u8 target_021a0a30[];
extern u32 gNoCallback[];
extern u8 target_0219f010[];
}

#define W(o) (*(u32 *)(g + (o)))
#define S32(o) (*(s32 *)(a + (o)))
#define U32(o) (*(u32 *)(a + (o)))

/* The control inside the scene (a second base class), null for a null scene,
 * as C++ converts the pointer. */
static inline u8 *Sub(u8 *a) { return a ? a + 0x38 : a; }

/* Builds the record DJ screen: loads the pictures and messages of both
 * screens, attaches its lists, buttons and meters to their layout tables,
 * writes the record's title and maker and puts the knobs and the timing at
 * their start. */
extern "C" void SetUpRecordDj(u8 *a)
{
    struct {
        u8 buf10[0x10];
        u8 buf20[0x18];
        u8 buf38[0x10];
        BgSetup buf48;
        u8 buf60[0x10];
        BgSetup buf70;
        u8 str88[0x4c];
        u8 strd4[0x100];
    } f;
    u8 *g;
    int i;
    u8 **gp = &gSaveWriteRecord;

    DestroySceneBuffers(a);
    InitializeScenePromptControls(a);
    ResetScreenSettings(gScreens);
    g = gScreens;
    W(0x130) = 0;
    W(0x188) = 1;
    W(0x14c) = 0;
    W(0x158) = 4;
    W(0x190) = 1;
    W(0x64) = 1;
    W(0x10) = 0x13;
    W(0x138) = 0x11;
    ApplyDisplaySettings(gScreens);
    SetRomDirectory(str_Menu_RPlay);
    LoadPaletteFile(gPalettes + GetPaletteIndexForTarget(0x14) * 0xc, str_RPlayB_NCLR, 0);
    LoadPaletteFile(gPalettes + GetPaletteIndexForTarget(0x24) * 0xc, str_RPlayB_NCLR, 0);
    LoadPaletteFile(gPalettes + GetPaletteIndexForTarget(0x18) * 0xc, str_RPlayO_NCLR, 0);
    LoadPaletteFile(gPalettes + GetPaletteIndexForTarget(0x28) * 0xc, str_RPlayO_NCLR, 0);
    LoadCharacterGraphicsFile(0x14, str_RPlayB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x24, str_RPlayB_NCGR_P, 0, 1);
    LoadObjCharFile(0x10, str_RPlayO_NCGR_P, 0, 1);
    LoadObjCharFile(0x20, str_RPlayO_NCGR_P, 0, 1);
    ResetBackgroundLayers(gBgLayers);
    SetTilemapFormatAndSize(gSubBg1, 1, 0);
    for (i = 0; i < 8; i++)
        gBgLayers[0x10 + i * 0x14] = 1;
    FillTilemapRange(gMainBg1, 0);
    FillTilemapRange(target_021a0af8, 0);
    FillTilemapRange(target_021a0b0c, 0);
    FillTilemapRange(target_021a0b20, 0);
    FillTilemapRange(gSubBg1, 0);
    FillTilemapRange(target_021a0b48, 0);
    LoadScreenTilemap(gBgLayers, str_RPlayDJ1_NSCR, 0, 0);
    LoadScreenTilemap(target_021a0b20, str_RPlayDJ0_NSCR, 0, 0);
    gBgLayers[0x10] = 1;
    gBgLayers[0x60] = 1;
    U32(0x24c8) = LoadCellBankFile(a + 0x24d0, str_RPlay_NCER, 0);
    U32(0x24cc) = LoadAnimationBankFile(a + 0x24d4, str_RPlay_NANR, 0);
    ClearVramTile(0x14, 0);
    ClearVramTile(0x15, 0);
    ClearVramTile(0x16, 0);
    ClearVramTile(0x17, 0);

    AttachSpriteWidgetToVector(a + 0x24d8, a + 0x25b0, gRecordDjExitLayout, 1, Sub(a), U32(0x24d0), U32(0x24d4), 0);
    AttachSpriteWidgetToVector(a + 0x2720, a + 0x27f8, gRecordDjControlLayout, 0x22, Sub(a), U32(0x24d0), U32(0x24d4), 0);
    AttachSpriteWidgetToVector(a + 0x58d8, a + 0x59b0, gRecordDjPatternLayout, 0x18, Sub(a), U32(0x24d0), U32(0x24d4), 0);
    AttachSpriteWidgetToVector(a + 0x7c30, a + 0x7d08, gRecordDjTrackLayout, 5, Sub(a), U32(0x24d0), U32(0x24d4), 0);
    AttachSpriteWidgetToVector(a + 0x8438, a + 0x8510, gRecordDjEffectLayout, 5, Sub(a), U32(0x24d0), U32(0x24d4), 0);
    AttachSpriteWidgetToVector(a + 0x8c40, a + 0x8d18, gRecordDjPadLayout, 0x10, Sub(a), U32(0x24d0), U32(0x24d4), 0);
    AttachSpriteWidgetToVector(a + 0xa418, a + 0xa4f0, gRecordDjSpeakerLayout, 2, Sub(a), U32(0x24d0), U32(0x24d4), 0);
    AttachSpriteWidgetToVector(a + 0xa7d0, a + 0xa8a8, gRecordDjMeterLayout, 0x14, Sub(a), U32(0x24d0), U32(0x24d4), 0);
    AttachSpriteWidgetToVector(a + 0xc568, a + 0xc640, gRecordDjCardLayout, 7, Sub(a), U32(0x24d0), U32(0x24d4), 0);

    AddDisplayChild(a + 0x38, a + 0x24d8);
    AddDisplayChild(a + 0x38, a + 0x2720);
    AddDisplayChild(a + 0x38, a + 0x58d8);
    AddDisplayChild(a + 0x38, a + 0x7c30);
    AddDisplayChild(a + 0x38, a + 0x8438);
    AddDisplayChild(a + 0x38, a + 0x8c40);
    AddDisplayChild(a + 0x38, a + 0xa418);
    AddDisplayChild(a + 0x38, a + 0xa7d0);
    AddDisplayChild(a + 0x38, a + 0xc568);
    AddDisplayChild(a + 0x38, a + 0xd050);

    *(u8 **)(a + 0xd0a8) = Sub(a);
    a[0xd071] = (a[0xd071] & ~1) | 1;
    (*gp)[0x34] = 0;
    DrawSpriteText_0203753c(a + 0xc640, (*gp) + 0x1c, 0);

    NNS_G2dCharCanvasInitForOBJ1D(&f.buf70, 0x6600000 + (GetSpriteTileNumber(a + 0xc878) << 7), 8, 2, 4);
    f.buf70.vt[1](&f.buf70, 0);
    NNS_G2dTextCanvasInit(f.buf60, &f.buf70, gFont, 0, 1);
    (*gp)[0x5a] = 0;
    DrawOrientedText(f.buf60, 0x20, 9, 1, 0x212, (*gp) + 0x48);
    SetEntryAnimation(a + 0xc920, (*gp)[0xa5], 0);
    if ((*gp)[0xa5] == 0) {
        NNS_G2dCharCanvasInitForOBJ1D(&f.buf48, 0x6600000 + (GetSpriteTileNumber(a + 0xcb58) << 7), 8, 4, 4);
        f.buf48.vt[1](&f.buf48, 0);
        NNS_G2dTextCanvasInit(f.buf38, &f.buf48, target_021a0a30, 0, 2);
        (*gp)[0x47] = 0;
        FormatCaseBrand(f.strd4, (*gp) + 0x35, 1);
        DrawOrientedText(f.buf38, 0x20, 0x11, 0xe, 0x412, f.strd4);
        SetControlVisibility(a + 0xca90, 1);
    } else {
        SetControlVisibility(a + 0xca90, 0);
    }
    NNS_G2dCharCanvasInitForBG(f.buf20, GetGraphicsTileBase(0x24) + 0x2c00, 0x18, 4, 4);
    NNS_G2dMapScrToCharText(GetBackgroundMapAddress(0x24), 0x18, 4, 5, 0x13, 0x20, 0x160, 0);
    NNS_G2dTextCanvasInit(f.buf10, f.buf20, gFont, 0, 1);
    (*gp)[0xa3] = 0;
    {
        s8 *name = (s8 *)((*gp) + 0x5b);
        if (name != 0 && *name != 0) {
            FormatTwoLineText(name, f.str88);
            DrawOrientedText(f.buf10, 0x60, 4, 0xf, 0x211, f.str88);
        }
    }
    a[0xd15c] = 0;
    S32(0xd160) = 0;
    if ((*gp)[0x102] == 0)
        S32(0xd160) = -1;
    S32(0xd164) = S32(0xd160) + 1;
    if ((*gp)[0x102] == 0)
        S32(0xd164) = -1;
    if ((*gp)[0x102] <= 1)
        S32(0xd164) = 0;
    a[0xd168] = 0;
    InitTempoTiming(a + 0xd1a4, 0);
    U32(0xd1a8) = (*gp)[0x100];
    S32(0xd1ac) = (*gp)[0x101] * 10 + 0x3c;
    SetSpriteAnimationIndex(a + 0xccc8, (s16)((*gp)[0x101] + 0x18));
    if ((*gp)[0x100] != 0) {
        SetSpriteAnimationIndex(a + 0xce38, 0x2b);
        SetControlVisibility(a + 0xcd70, 1);
    } else {
        SetSpriteAnimationIndex(a + 0xce38, 0x2c);
        SetControlVisibility(a + 0xcd70, 0);
    }
    for (i = (*gp)[0x102]; i < 0x18; i++) {
        SetEntryAnimation(a + 0x59b0 + i * 0x170, 0, 2);
        U32(i * 0x170 + 0x5a1c) = gNoCallback[0];
        U32(i * 0x170 + 0x5a20) = gNoCallback[1];
    }
    SetEntryAnimation(a + 0x2c48, 0, S32(0xd160) << 1);
    HighlightRecordDjPattern(a);
    ((Slot *)(a + 0x59b0 + S32(0xd160) * 0x170))->m4(0x8000);
    ShowRecordDjPitch(a);
    SetEntryAnimation(a + 0x8510 + (S32(0xd1d8) + 1) * 0x170, 0, 1);
    FinishSpriteImageAnimation(a + 0x8510 + (S32(0xd1d8) + 1) * 0x170 + 0xc8);
    a[0x3007] = (a[0x3007] & ~1) | 1;
    UpdateSpriteImageMatrix(a + 0x2ff0);
    a[0x9246] = 0;
    a[0x9806] = 0;
    a[0x8f66] = 1;
    a[0x9526] = 1;
    a[0x90d6] = 1;
    a[0x9696] = 1;
    a[0x8df6] = 2;
    a[0x93b6] = 2;
    if (GetTransferWorkerHolder() != 0) {
        SetControlVisibility(a + 0xcee0, 1);
        SetSpriteAnimationIndex(a + 0xcfa8, (s16)(0x126 - Transfer_GetLinkLevel(GetTransferHolder())));
    } else {
        SetControlVisibility(a + 0xcee0, 0);
    }
    U32(0xd1c4) = 0x800;
    target_0219f010[0xec] = 0x3f;
    *(u16 *)(a + 0x8526) = 0xa0;
    StartDisplayFade(a + 0xd050, 1, 0x10, 1, 1);
    U32(0xd104) = gNoCallback[0];
    U32(0xd108) = gNoCallback[1];
}
