/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpMessageBoard ov009_021deb28_usa_Function
#define gMainBg1 target_021a0ae4
#define gBgLayers target_021a0ad0
#define AddDisplayChild target_02010eb0
#define FillTilemapRange target_02008e20
#define FillTileRect_02008ec0 target_02008ec0
#define LoadScreenTilemap target_02009380
#define gScreens target_020c94f4
#define gSubBg1 target_021a0b34
#define gNoCallback target_020bfc00
#define str_BrowserB1_NCLR target_021e3c7c
#define str_BrowserO1_NCLR target_021e3c8c
#define LoadCharacterGraphicsFile target_020088e0
#define LoadObjCharFile target_0200aff0
#define SetTilemapFormatAndSize target_02008ddc
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define ClearVramTile target_020085c0
#define SetControlVisibility target_0200ea20
#define DrawThreadTitle target_021e0dcc
#define CopyTilemapRectangle target_0200906c
#define gMessageBank target_021a2760
#define gPalettes target_021a0a6c
#define gSaveManager target_021a2d24
#define gBoardThreadOrder target_021a5855
#define SetUpMessageBoard_data_021e0f60 target_021e0f60
#define SetUpMessageBoard_data_021e0f7c target_021e0f7c
#define str_Menu_Browser target_021e3c6c
#define str_BrowserB0_NCGR_P target_021e3c9c
#define str_BrowserB1_NCGR_P target_021e3cb0
#define str_BrowserO0_NCGR_P target_021e3cc4
#define str_BrowserO1_NCGR_P target_021e3cd8
#define str_BrowserBPC_NSCR target_021e3cec
#define str_BrowserBThread_NSCR target_021e3cfc
#define str_BrowserBPCstart_NSCR target_021e3d10
#define str_BrowserTWindow_NSCR target_021e3d28
#define str_BrowserTPC_NSCR target_021e3d3c
#define str_Browser0_NCER_P target_021e3d4c
#define str_Browser0_NANR_P target_021e3d5c
#define str_Browser1_NCER target_021e3d6c
#define str_Browser1_NANR target_021e3d7c
#define SetUpMessageBoard_data_021e236c target_021e236c
#define SetUpMessageBoard_data_021e1018 target_021e1018
#define SetUpMessageBoard_data_021e10d8 target_021e10d8
#define SetUpMessageBoard_data_021e0f98 target_021e0f98
#define ReleaseMessageBoardResources target_021df5ac
#define InitializeScenePromptControls target_02035678
#define LoadMessageBank target_0200c2e0
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define SetRomDirectory target_0200136c
#define GetPaletteIndexForTarget target_02007eb0
#define LoadPaletteFile target_02007a58
#define ResetBackgroundLayers target_02009b20
#define AttachSpriteWidgetToVector target_020114b0
#define SizeMenuScrollBar target_021e0098
#define GetTilemapCellByIndex target_0200962c
#define AdvanceStepSequence target_02001c50
#define UpdateSpriteImageMatrix target_0200a90c
#define StartDisplayFade target_02012198
#define PlaySoundOnce target_02005bbc
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define U8(o) (*(u8 *)(self + (o)))
#define U16(o) (*(u16 *)(self + (o)))
#define S16(o) (*(s16 *)(self + (o)))
#define U32(o) (*(u32 *)(self + (o)))
#define S32(o) (*(s32 *)(self + (o)))
#define G32(o) (*(s32 *)(gScreens + (o)))
#define OWNER (self != 0 ? self + 0x38 : (u8 *)0)

extern "C" {
extern u8 gScreens[];
extern u8 gMessageBank[];
extern u8 gPalettes[];
extern u8 gBgLayers[];
extern u8 gMainBg1[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 gSubBg1[];
extern u8 target_021a0b48[];
extern u8 gSaveManager[];
extern u8 gBoardThreadOrder[];
extern u32 gNoCallback[];
extern s32 SetUpMessageBoard_data_021e0f60[];
extern s32 SetUpMessageBoard_data_021e0f7c[];
extern char str_Menu_Browser[];
extern char str_BrowserB1_NCLR[];
extern char str_BrowserO1_NCLR[];
extern char str_BrowserB0_NCGR_P[];
extern char str_BrowserB1_NCGR_P[];
extern char str_BrowserO0_NCGR_P[];
extern char str_BrowserO1_NCGR_P[];
extern char str_BrowserBPC_NSCR[];
extern char str_BrowserBThread_NSCR[];
extern char str_BrowserBPCstart_NSCR[];
extern char str_BrowserTWindow_NSCR[];
extern char str_BrowserTPC_NSCR[];
extern char str_Browser0_NCER_P[];
extern char str_Browser0_NANR_P[];
extern char str_Browser1_NCER[];
extern char str_Browser1_NANR[];
extern u8 target_021e1d2c[];
extern u8 SetUpMessageBoard_data_021e236c[];
extern u8 SetUpMessageBoard_data_021e1018[];
extern u8 target_021e206c[];
extern u8 SetUpMessageBoard_data_021e10d8[];
extern u8 SetUpMessageBoard_data_021e0f98[];

void ReleaseMessageBoardResources(u8 *);
void InitializeScenePromptControls(u8 *);
void LoadMessageBank(void *, int);
void ResetScreenSettings(void *);
void ApplyDisplaySettings(void *);
void SetRomDirectory(const char *);
int GetPaletteIndexForTarget(int);
void LoadPaletteFile(void *, const char *, int);
void LoadCharacterGraphicsFile(int, const char *, int, int);
void LoadObjCharFile(int, const char *, int, int);
void ResetBackgroundLayers(void *);
void SetTilemapFormatAndSize(void *, int, int);
void FillTilemapRange(void *, int);
void LoadScreenTilemap(void *, const char *, int, int);
u32 LoadCellBankFile(void *, const char *, int);
u32 LoadAnimationBankFile(void *, const char *, int);
void ClearVramTile(int, int);
void AttachSpriteWidgetToVector(void *, void *, void *, int, void *, u32, u32, int);
void AddDisplayChild(void *, void *);
void SetControlVisibility(void *, int);
void SizeMenuScrollBar(u8 *);
void DrawThreadTitle(u8 *, int);
int GetTilemapCellByIndex(void *, int);
void FillTileRect_02008ec0(void *, int, int, int, int, int);
void CopyTilemapRectangle(void *, int, int, int, int, void *, int, int);
void AdvanceStepSequence(void *, int);
void UpdateSpriteImageMatrix(void *);
void StartDisplayFade(void *, int, int, int, int);
void PlaySoundOnce(void *, int);

#define LOAD_PAL(slot, name) \
    LoadPaletteFile(gPalettes + 12 * GetPaletteIndexForTarget(slot), name, 0)

#define MAKE_LIST(a0, a1, tbl, n, lo, hi) \
    AttachSpriteWidgetToVector(self + (a0), self + (a1), tbl, n, OWNER, U32(lo), U32(hi), 0)

#define SET_FLAGS(p) \
    *(u16 *)((p) + 0x164) = (u16)((*(u16 *)((p) + 0x164) & ~0xc00) | 0x800)

#define DRAW_TAIL(r5)                                              \
    FillTileRect_02008ec0(gMainBg1, 2, 0, 0x1b, 1, r5);           \
    FillTileRect_02008ec0(gMainBg1, 1, 0x2e, 0x1c, 0x12, r5)

/* Builds the message board: loads the fonts, pictures and messages of both
 * screens, attaches its lists and buttons to their layout tables and fills
 * the thread list. */
void SetUpMessageBoard(u8 *self)
{
    int i;
    int n;
    int idx;
    int r5;
    s32 v;

    ReleaseMessageBoardResources(self);
    InitializeScenePromptControls(self);
    LoadMessageBank(gMessageBank, 0x21);
    ResetScreenSettings(gScreens);
    G32(0x130) = 0;
    G32(0x24) = 2;
    G32(0x64) = 1;
    G32(0x68) = 2;
    G32(0x6c) = 0;
    G32(0x13c) = 2;
    G32(0x18c) = 2;
    G32(0x190) = 3;
    G32(0x10) = 0x17;
    G32(0x138) = 0x13;
    ApplyDisplaySettings(gScreens);
    SetRomDirectory(str_Menu_Browser);

    LOAD_PAL(0x14, str_BrowserB1_NCLR);
    LOAD_PAL(0x24, str_BrowserB1_NCLR);
    LOAD_PAL(0x18, str_BrowserO1_NCLR);
    LOAD_PAL(0x28, str_BrowserO1_NCLR);

    LoadCharacterGraphicsFile(0x14, str_BrowserB0_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x24, str_BrowserB1_NCGR_P, 0, 1);
    LoadObjCharFile(0x10, str_BrowserO0_NCGR_P, 0, 1);
    LoadObjCharFile(0x20, str_BrowserO1_NCGR_P, 0, 1);

    ResetBackgroundLayers(gBgLayers);
    SetTilemapFormatAndSize(target_021a0b20, 2, 0);
    SetTilemapFormatAndSize(gMainBg1, 2, 0);
    for (i = 0; i < 8; i++)
        gBgLayers[0x10 + i * 0x14] = 1;
    FillTilemapRange(gMainBg1, 0);
    FillTilemapRange(target_021a0af8, 0);
    FillTilemapRange(target_021a0b0c, 0);
    FillTilemapRange(target_021a0b20, 0);
    FillTilemapRange(gSubBg1, 0);
    FillTilemapRange(target_021a0b48, 0);

    LoadScreenTilemap(gBgLayers, str_BrowserBPC_NSCR, 0, 0);
    LoadScreenTilemap(gMainBg1, str_BrowserBThread_NSCR, 0, 0);
    LoadScreenTilemap(target_021a0af8, str_BrowserBPCstart_NSCR, 0, 0);
    LoadScreenTilemap(target_021a0b20, str_BrowserTWindow_NSCR, 0, 0);
    LoadScreenTilemap(gSubBg1, str_BrowserTPC_NSCR, 0, 0);
    gBgLayers[0x10] = 1;
    gBgLayers[0x24] = 1;
    gBgLayers[0x60] = 1;
    gBgLayers[0x74] = 1;

    U32(0x24c8) = LoadCellBankFile(self + 0x24d0, str_Browser0_NCER_P, 1);
    U32(0x24cc) = LoadAnimationBankFile(self + 0x24d4, str_Browser0_NANR_P, 1);
    U32(0x24d8) = LoadCellBankFile(self + 0x24e0, str_Browser1_NCER, 0);
    U32(0x24dc) = LoadAnimationBankFile(self + 0x24e4, str_Browser1_NANR, 0);

    for (i = 0x14; i < 0x18; i++)
        ClearVramTile(i, 0);
    for (i = 0x24; i < 0x28; i++)
        ClearVramTile(i, 0);

    MAKE_LIST(0x3be8, 0x3cc0, target_021e1d2c, 1, 0x24d0, 0x24d4);
    MAKE_LIST(0x3e30, 0x3f08, SetUpMessageBoard_data_021e236c, 0x64, 0x24d0, 0x24d4);
    MAKE_LIST(0xcec8, 0xcfa0, SetUpMessageBoard_data_021e1018, 3, 0x24d0, 0x24d4);
    MAKE_LIST(0xd3f0, 0xd4c8, target_021e206c, 0xc, 0x24d0, 0x24d4);
    MAKE_LIST(0xe608, 0xe6e0, SetUpMessageBoard_data_021e10d8, 0x1b, 0x24e0, 0x24e4);
    MAKE_LIST(0x10db0, 0x10e88, SetUpMessageBoard_data_021e0f98, 2, 0x24d0, 0x24d4);

    AddDisplayChild(self + 0x38, self + 0x3e30);
    AddDisplayChild(self + 0x38, self + 0xcec8);
    AddDisplayChild(self + 0x38, self + 0xd3f0);
    AddDisplayChild(self + 0x38, self + 0xe608);
    AddDisplayChild(self + 0x38, self + 0x3be8);
    AddDisplayChild(self + 0x38, self + 0x10db0);
    AddDisplayChild(self + 0x38, self + 0x11168);

    *(u8 **)(self + 0x111c0) = OWNER;
    U8(0x11189) |= 1;

    for (i = 0; i < 0x14; i++) {
        u8 *base = self + 0x3f08;
        u8 *a = base + i * 0x170;
        u8 *b = base + (i + 0x14) * 0x170;
        u8 *c = base + (i + 0x28) * 0x170;
        u8 *d = base + (i + 0x3c) * 0x170;
        SET_FLAGS(a);
        SET_FLAGS(b);
        SET_FLAGS(c);
        SET_FLAGS(d);
        a[0xde] = 2;
        b[0xde] = 2;
        c[0xde] = 2;
        d[0xde] = 0;
    }
    U8(0xd07e) = 1;
    U8(0xd1ee) = 3;
    U8(0xd35e) = 3;

    U32(0x11258) = 0;
    for (i = 0; i < 0x80; i++) {
        if (gSaveManager[0x2bb1 + i] != 0)
            U32(0x11258)++;
    }
    if (U32(0x11258) == 0)
        SetControlVisibility(self + 0xcfa0, 0);

    SizeMenuScrollBar(self);
    idx = gBoardThreadOrder[U32(0x1125c)];
    n = S32(0x11258) - 1;
    U32(0x11260) = idx;
    if (U8(0x24e8 + idx) == 0)
        DrawThreadTitle(self, idx);

    U16(0xd296) = (u16)(S16(0x3f1e) + n * 0x13 + 0xf);
    r5 = GetTilemapCellByIndex(gMainBg1, 0);
    if (U32(0x11258) == 0) {
        FillTileRect_02008ec0(gMainBg1, 2, 0, 0x1b, 0x13, r5);
        FillTileRect_02008ec0(gMainBg1, 2, 0, 0x1b, 1, r5);
        DRAW_TAIL(r5);
    } else if (n < 7) {
        FillTileRect_02008ec0(gMainBg1, 2, SetUpMessageBoard_data_021e0f60[n], 0x1b, SetUpMessageBoard_data_021e0f7c[n], r5);
        FillTileRect_02008ec0(gMainBg1, 2, 0, 0x1b, 1, r5);
        DRAW_TAIL(r5);
    } else {
        CopyTilemapRectangle(gMainBg1, 0, 0x13, 0x1c, 0x13, gMainBg1, 0, 0);
        CopyTilemapRectangle(gMainBg1, 0, 0x26, 0x1c, 0x13, gMainBg1, 0, 0);
        DRAW_TAIL(r5);
    }

    U32(0x11248) = 0;
    AdvanceStepSequence(self + 0x11244, 0);

    U32(0x112a4) = 0xa0;
    G32(0x1e0) = -0xa0;
    U16(0xe61e) = (u16)U32(0x112a4);
    U32(0x11264) = (u32)-0x98;
    G32(0xc0) = -0x98;
    v = -S32(0x11264);
    U16(0x3e46) = (u16)(v % 0xab);
    U16(0xcede) = (u16)(-S32(0x11264));

    U8(0x3c08) |= 0x80;
    U8(0x3e50) |= 0x80;
    U8(0xd410) |= 0x80;
    U8(0x110d7) |= 1;
    UpdateSpriteImageMatrix(self + 0x110c0);

    if (U32(0x11258) == 0)
        SetControlVisibility(self + 0x3e30, 0);

    for (i = 0; i < 0x10; i++) {
        if (U8(0x24e8 + i) == 0)
            DrawThreadTitle(self, i);
    }

    StartDisplayFade(self + 0x11168, 1, 0x10, 1, 1);
    U32(0x1121c) = gNoCallback[0];
    U32(0x11220) = gNoCallback[1];
    PlaySoundOnce(self + 0x128, 0x13a);
}
}
