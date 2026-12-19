/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpComicPlayer ov028_021de9d8_usa_Function
#define AddDisplayChild target_02010eb0
#define ClearVramTile target_020085c0
#define gBgLayers target_021a0ad0
#define gComicSteps target_021dfa68
#define PushMotionKeyframe target_0200d78c
#define ClearMotion target_0200d814
#define gScreens target_020c94f4
#define SetRomDirectory target_0200136c
#define LoadFile target_02001304
#define NNS_G2dFontInitAuto target_02089fc4
#define LoadPaletteFileForTarget target_02007f08
#define LoadCharacterGraphicsFile target_020088e0
#define AllocateTilemapCells target_02008d08
#define LoadScreenTilemap target_02009380
#define CopyWholeTilemap target_02008fac
#define PushShownMotionKeyframe target_0200d75c
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimParams target_020118bc
#define gPalettes target_021a0a6c
#define ReleaseComicPlayerResources target_021df180
#define InitializeScenePromptControls target_02035678
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define LoadPaletteFile target_02007a58
#define LoadObjCharFile target_0200aff0
#define InitCanvasSurface target_01ff82f0
#define ResetBackgroundLayers target_02009b20
#define ClearAllBgLayers target_02009b8c
#define ConstructTilemap target_02008c18
#define SetTilemapPalette target_020095d4
#define DestructTilemap target_02008c44
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define SetMotionReverse target_0200ee2c
#define JumpObjectMotionToEnd target_0200e360
#define DrawComicTitlePage target_021df664
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define UpdateTransferCountDisplay target_021df880
#define SetParkedSlideInFromLeft target_0200f888
#define SetParkedSlideInFromRight target_0200f828
#define SetComicButtonsActive target_021df840
#define DrawComicPanel target_021df540
#define NextMicrogameRandomValue target_01ff8024
#define LoadScreenSoundGroup target_0200604c
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define PlaySoundIfEnabled target_02005b84
#define gSaveManagerHigh target_021cad24
#define str_Common_ov028 target_021dfea0
#define str_OrderFont24_NFTR_ov028 target_021dfea8
#define str_OrderFont16_NFTR_ov028 target_021dfebc
#define str_Menu_MPlay target_021dfed0
#define str_MPlayB_NCLR target_021dfedc
#define str_MPlayO_NCLR target_021dfee8
#define str_MPlayBTitle_NCLR target_021dfef4
#define str_MPlayB_NCGR_P target_021dff08
#define str_MPlayBTitle_NCGR_P target_021dff18
#define str_MPlayO_NCGR_P target_021dff2c
#define str_MPlayTitle_NSCR target_021dff3c
#define str_MPlayCanvas_NSCR target_021dff4c
#define str_MPlay_NCER target_021dff60
#define str_MPlay_NANR target_021dff6c
#define SetUpComicPlayer_data_021df99c target_021df99c
#define SetUpComicPlayer_data_021df95c target_021df95c
#define gRandom target_01ffe200
#define gSound target_020ca010
#define gComicStartJingles target_021df94c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef void (*VFn)(void *, void *, void *);

extern "C" {
void ReleaseComicPlayerResources(u8 *);
void InitializeScenePromptControls(u8 *);
void SetRomDirectory(void *);
void *LoadFile(void *, s32);
void NNS_G2dFontInitAuto(void *, void *);
void ResetScreenSettings(void *);
void ApplyDisplaySettings(void *);
void LoadPaletteFileForTarget(void *, s32, void *, s32);
void LoadPaletteFile(void *, void *, s32);
void LoadCharacterGraphicsFile(s32, void *, s32, s32);
void LoadObjCharFile(s32, void *, s32, s32);
void InitCanvasSurface(void *, s32, s32);
void ResetBackgroundLayers(void *);
void AllocateTilemapCells(void *, s32);
void ClearAllBgLayers(void *);
void ConstructTilemap(void *);
void LoadScreenTilemap(void *, void *, s32, s32);
void SetTilemapPalette(void *, s32);
void CopyWholeTilemap(void *, s32, void *);
void DestructTilemap(void *);
s32 LoadCellBankFile(void *, void *, s32);
s32 LoadAnimationBankFile(void *, void *, s32);
void ClearVramTile(s32, s32);
void AddDisplayChild(void *, void *);
void ClearMotion(void *);
void PushShownMotionKeyframe(void *, s32, s32, s32, s32, s32);
void PushMotionKeyframe(void *, s32, s32, s32, s32, s32, s32);
void SetMotionReverse(void *, s32);
void JumpObjectMotionToEnd(void *);
void DrawComicTitlePage(u8 *);
void AttachSpriteWidgetToVector(void *, void *, void *, s32, void *, s32, s32, s32);
void SetSpriteAnimParams(void *, s32, s32, s32);
void SetSpriteAnimationIndex(void *, s32);
void SetControlVisibility(void *, s32);
void UpdateTransferCountDisplay(u8 *);
void SetParkedSlideInFromLeft(void *, s32);
void SetParkedSlideInFromRight(void *, s32);
void SetComicButtonsActive(u8 *, s32);
void DrawComicPanel(u8 *);
u32 NextMicrogameRandomValue(void *);
void LoadScreenSoundGroup(void *, s32);
s32 IsSaveFlag2ClearOrEditLocked(void);
void PlaySoundIfEnabled(void *, u16);

extern u8 gSaveManagerHigh[];
extern u8 str_Common_ov028[];
extern u8 str_OrderFont24_NFTR_ov028[];
extern u8 str_OrderFont16_NFTR_ov028[];
extern u8 gScreens[];
extern u8 str_Menu_MPlay[];
extern u8 gPalettes[];
extern u8 str_MPlayB_NCLR[];
extern u8 str_MPlayO_NCLR[];
extern u8 str_MPlayBTitle_NCLR[];
extern u8 str_MPlayB_NCGR_P[];
extern u8 str_MPlayBTitle_NCGR_P[];
extern u8 str_MPlayO_NCGR_P[];
extern u8 gBgLayers[];
extern u8 target_021a0b48[];
extern u8 target_021a0af8[];
extern u8 str_MPlayTitle_NSCR[];
extern u8 str_MPlayCanvas_NSCR[];
extern u8 str_MPlay_NCER[];
extern u8 str_MPlay_NANR[];
extern s32 gComicSteps[];
extern u8 SetUpComicPlayer_data_021df99c[];
extern u8 target_021dfb20[];
extern u8 target_021dfae0[];
extern u8 SetUpComicPlayer_data_021df95c[];
extern u8 gRandom[];
extern u8 gSound[];
extern u16 gComicStartJingles[];
}

#define W(o) (*(s32 *)(p + (o)))
#define H(o) (*(u16 *)(p + (o)))
#define G(o) (*(s32 *)(gScreens + (o)))
#define BASE38 ((void *)(p != 0 ? p + 0x38 : p))
#define VCALL(obj, a, b) ((*(VFn *)(*(u8 **)(obj) + 0x38))((obj), (a), (b)))

/* Builds the comic player: loads its pictures and both fonts, writes the
 * comic's title and subtitle in the comic's own colours and picks the jingle
 * at random. */
extern "C" void SetUpComicPlayer(u8 *p)
{
    u8 buf[0x14];
    void *r;
    u8 *q;

    ReleaseComicPlayerResources(p);
    InitializeScenePromptControls(p);
    W(0x3244) = *(s32 *)(gSaveManagerHigh + 0xb2c);
    SetRomDirectory(str_Common_ov028);
    r = LoadFile(str_OrderFont24_NFTR_ov028, 0);
    *(void **)(p + 0x3248) = r;
    NNS_G2dFontInitAuto(p + 0x324c, r);
    r = LoadFile(str_OrderFont16_NFTR_ov028, 0);
    *(void **)(p + 0x3254) = r;
    NNS_G2dFontInitAuto(p + 0x3258, r);

    ResetScreenSettings(gScreens);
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
    ApplyDisplaySettings(gScreens);

    SetRomDirectory(str_Menu_MPlay);
    LoadPaletteFileForTarget(gPalettes, 0x34, str_MPlayB_NCLR, 0);
    LoadPaletteFileForTarget(gPalettes, 0x38, str_MPlayO_NCLR, 0);
    LoadPaletteFile(p + 0x2514, str_MPlayBTitle_NCLR, 0);
    LoadCharacterGraphicsFile(0x34, str_MPlayB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x36, str_MPlayBTitle_NCGR_P, 0, 1);
    LoadObjCharFile(0x30, str_MPlayO_NCGR_P, 0, 1);
    InitCanvasSurface(p + 0x24d8, 0x18, 0x10);
    H(0x24ec) = 0;
    ResetBackgroundLayers(gBgLayers);
    AllocateTilemapCells(target_021a0b48, 2);
    AllocateTilemapCells(target_021a0af8, 2);
    ClearAllBgLayers(gBgLayers);
    gBgLayers[0x60] = 1;
    gBgLayers[0x88] = 1;
    gBgLayers[0x9c] = 1;
    gBgLayers[0x10] = 1;
    gBgLayers[0x38] = 1;
    gBgLayers[0x4c] = 1;

    ConstructTilemap(buf);
    LoadScreenTilemap(buf, str_MPlayTitle_NSCR, 0, 0);
    SetTilemapPalette(buf, 3);
    CopyWholeTilemap(target_021a0b48, 0, buf);
    CopyWholeTilemap(target_021a0af8, 0, buf);
    LoadScreenTilemap(p + 0x2500, str_MPlayCanvas_NSCR, 0, 0);
    DestructTilemap(buf);

    W(0x24c8) = LoadCellBankFile(p + 0x24d0, str_MPlay_NCER, 0);
    W(0x24cc) = LoadAnimationBankFile(p + 0x24d4, str_MPlay_NANR, 0);

    ClearVramTile(0x14, 0);
    ClearVramTile(0x15, 0);
    ClearVramTile(0x16, 0);
    ClearVramTile(0x17, 0);
    ClearVramTile(0x24, 0);
    ClearVramTile(0x25, 0);
    ClearVramTile(0x26, 0);
    ClearVramTile(0x27, 0);

    *(void **)(p + 0x2f20) = BASE38;
    AddDisplayChild(p + 0x2ec8, p + 0x2fa0);
    AddDisplayChild(p + 0x2ec8, p + 0x307c);
    ClearMotion(p + 0x2eec);
    PushShownMotionKeyframe(p + 0x2eec, 0, -1, 0, 0, 1);
    PushShownMotionKeyframe(p + 0x2eec, 0xc, -1, 0, 0xc0, 0);
    SetMotionReverse(p + 0x2ec8, 0);
    JumpObjectMotionToEnd(p + 0x2ec8);

    W(0x2f24) = gComicSteps[0x18 / 4];
    W(0x2f28) = gComicSteps[0x1c / 4] - 0x70;
    W(0x2f7c) = gComicSteps[0x28 / 4];
    W(0x2f80) = gComicSteps[0x2c / 4] - 0x70;
    W(0x2f74) = gComicSteps[0x38 / 4];
    W(0x2f78) = gComicSteps[0x3c / 4] - 0x70;

    DrawComicTitlePage(p);
    AttachSpriteWidgetToVector(p + 0x2520, p + 0x25f8, SetUpComicPlayer_data_021df99c, 1, BASE38, W(0x24d0), W(0x24d4), 0);
    *(void **)(p + 0x2578) = BASE38;
    q = p + 0x2520;
    ClearMotion(q + 0x24);
    PushMotionKeyframe(q + 0x24, 0, -1, 0, 0, 0, 0);
    PushMotionKeyframe(q + 0x24, 8, -1, 0, 0, 0, 1);
    AddDisplayChild(p + 0x2ec8, p + 0x2520);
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
    SetParkedSlideInFromLeft(p + 0x2840, 0x30);
    SetParkedSlideInFromRight(p + 0x29b0, 0x30);
    SetComicButtonsActive(p, 0);
    VCALL(p + 0x2b20, target_021dfae0, BASE38);

    W(0x2b7c) = gComicSteps[0x30 / 4];
    W(0x2b80) = gComicSteps[0x34 / 4] - 0x70;
    ClearMotion(p + 0x2b44);
    PushMotionKeyframe(p + 0x2b44, 0, -1, 0, 0, 0, 0);
    PushMotionKeyframe(p + 0x2b44, 8, -1, 0, 0, 0, 1);
    SetSpriteAnimParams(p + 0x2be8, W(0x24d0), W(0x24d4), 0);
    VCALL(p + 0x2be8, SetUpComicPlayer_data_021df95c, BASE38);

    AddDisplayChild(p + 0x38, p + 0x2ec8);
    AddDisplayChild(p + 0x38, p + 0x2b20);
    AddDisplayChild(p + 0x38, p + 0x2768);
    AddDisplayChild(p + 0x38, p + 0x2be8);
    AddDisplayChild(p + 0x38, p + 0x2d58);
    AddDisplayChild(p + 0x38, p + 0x3158);

    *(void **)(p + 0x31b0) = BASE38;
    p[0x3179] = (p[0x3179] & ~1) | 1;
    DrawComicPanel(p);
    W(0x3260) = NextMicrogameRandomValue(gRandom) & 3;
    LoadScreenSoundGroup(gSound, 0x3c);
    if (IsSaveFlag2ClearOrEditLocked() != 0)
        PlaySoundIfEnabled(p + 0x3264, gComicStartJingles[W(0x3260)]);
}
