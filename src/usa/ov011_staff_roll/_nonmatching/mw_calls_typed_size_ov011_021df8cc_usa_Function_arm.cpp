/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupStaffRoll ov011_021df8cc_usa_Function
#define SetControlVisibility target_0200ea20
#define FillTilemapRange target_02008e20
#define LoadCharacterGraphicsFile target_020088e0
#define LoadScreenTilemap target_02009380
#define gBgLayers target_021a0ad0
#define SetTilemapFormatAndSize target_02008ddc
#define CopyWholeTilemap target_02008fac
#define AddDisplayChild target_02010eb0
#define gScreens target_020c94f4
#define SetSpriteAnimParams target_020118bc
#define gSound target_020ca010
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
#define gNoCallback target_020bfc00
#define str_StaffrollB_NCLR target_021e637c
#define str_StaffrollO_NCLR target_021e63b4
#define str_StaffrollB_NCGR_P target_021e63c4
#define str_StaffrollO_NCGR_P target_021e6418
#define SetRomDirectory target_0200136c
#define LoadObjCharFile target_0200aff0
#define gMessageBank target_021a2760
#define gPalettes target_021a0a6c
#define gSubBg3 target_021a0b5c
#define SetupStaffRoll_data_021e5b7c target_021e5b7c
#define SetupStaffRoll_data_021e5b88 target_021e5b88
#define str_Common_ov011 target_021e638c
#define str_OrderFont16_NFTR_ov011 target_021e6394
#define str_Menu_Staff target_021e63a8
#define str_StaffCopyRightsB_NCGR_P target_021e63d8
#define str_StaffBoardB_NCGR target_021e63f0
#define str_StaffEarthB_NCGR target_021e6404
#define str_StaffTitle_NSCR target_021e642c
#define str_StaffBoard_NSCR target_021e643c
#define str_StaffEarth_NSCR target_021e644c
#define str_Staffroll_NCER target_021e645c
#define str_Staffroll_NANR target_021e646c
#define gStaffPauseButtonLayout target_021e5c84
#define gStaffTargetLayout target_021e4320
#define gStaffDigitLayout target_021e3b38
#define gStaffStageLayout target_021e6084
#define gStaffBoardObjectLayout target_021e4120
#define gStaffPauseLayout target_021e5dcc
#define FreeStaffRollResources target_021e0324
#define InitializeScenePromptControls target_02035678
#define LoadFile target_02001304
#define NNS_G2dFontInitAuto target_02089fc4
#define LoadMessageBank target_0200c2e0
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define GetPaletteIndexForTarget target_02007eb0
#define LoadPaletteFile target_02007a58
#define ResetBackgroundLayers target_02009b20
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimationIndex target_0200aa2c
#define SetupStaffSection target_021e06b8
#define AdvanceStepSequence target_02001c50
#define InitFallingSceneParticles target_021e23ec
#define UpdateFallingSceneParticles target_021e24f4
#define LoadScreenSoundGroup target_0200604c
#define PlayMusicOnce target_02005f30
#define StartDisplayFade target_02012198
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define U8(o) (*(u8 *)(self + (o)))
#define U32(o) (*(u32 *)(self + (o)))
#define G32(o) (*(s32 *)(gScreens + (o)))
#define OWNER (self != 0 ? self + 0x38 : (u8 *)0)

typedef void (*VFn)(u8 *, int);

extern "C" {
extern u8 gScreens[];
extern u8 gSound[];
extern u8 gMessageBank[];
extern u8 gPalettes[];
extern u8 gBgLayers[];
extern u8 gMainBg1[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 gSubBg1[];
extern u8 target_021a0b48[];
extern u8 gSubBg3[];
extern u32 gNoCallback[];
extern const char *SetupStaffRoll_data_021e5b7c[];
extern const char *SetupStaffRoll_data_021e5b88[];
extern char str_Common_ov011[];
extern char str_OrderFont16_NFTR_ov011[];
extern char str_Menu_Staff[];
extern char str_StaffrollB_NCLR[];
extern char str_StaffrollO_NCLR[];
extern char str_StaffrollB_NCGR_P[];
extern char str_StaffCopyRightsB_NCGR_P[];
extern char str_StaffBoardB_NCGR[];
extern char str_StaffEarthB_NCGR[];
extern char str_StaffrollO_NCGR_P[];
extern char str_StaffTitle_NSCR[];
extern char str_StaffBoard_NSCR[];
extern char str_StaffEarth_NSCR[];
extern char str_Staffroll_NCER[];
extern char str_Staffroll_NANR[];
extern u8 gStaffPauseButtonLayout[];
extern u8 gStaffTargetLayout[];
extern u8 gStaffDigitLayout[];
extern u8 gStaffStageLayout[];
extern u8 gStaffBoardObjectLayout[];
extern u8 gStaffPauseLayout[];

void FreeStaffRollResources(u8 *);
void InitializeScenePromptControls(u8 *);
void SetRomDirectory(const char *);
u32 LoadFile(const char *, int);
void NNS_G2dFontInitAuto(void *, u32);
void LoadMessageBank(void *, int);
void ResetScreenSettings(void *);
void ApplyDisplaySettings(void *);
int GetPaletteIndexForTarget(int);
void LoadPaletteFile(void *, const char *, int);
void LoadCharacterGraphicsFile(int, const char *, int, int);
void LoadObjCharFile(int, const char *, int, int);
void ResetBackgroundLayers(void *);
void SetTilemapFormatAndSize(void *, int, int);
void FillTilemapRange(void *, int);
void CopyWholeTilemap(void *, int, void *);
void LoadScreenTilemap(void *, const char *, int, int);
u32 LoadCellBankFile(void *, const char *, int);
u32 LoadAnimationBankFile(void *, const char *, int);
void AttachSpriteWidgetToVector(void *, void *, void *, int, void *, u32, u32, int);
void SetSpriteAnimParams(void *, u32, u32, int);
void SetSpriteAnimationIndex(void *, int);
void AddDisplayChild(void *, void *);
void SetControlVisibility(void *, int);
void SetupStaffSection(u8 *);
void AdvanceStepSequence(void *, u32);
void InitFallingSceneParticles(u8 *);
void UpdateFallingSceneParticles(u8 *);
void LoadScreenSoundGroup(void *, int);
void PlayMusicOnce(void *, int);
void StartDisplayFade(void *, int, int, int, int);

#define LOAD_PAL(slot, name) \
    LoadPaletteFile(gPalettes + 12 * GetPaletteIndexForTarget(slot), name, 0)

#define MAKE_LIST(a0, a1, tbl, n) \
    AttachSpriteWidgetToVector(self + (a0), self + (a1), tbl, n, OWNER, U32(0x24d0), U32(0x24d4), 0)

#define ADD_CHILD(o) AddDisplayChild(self + 0x38, self + (o))
#define HIDE(o) SetControlVisibility(self + (o), 0)

/* Builds the staff roll: loads the pictures, fonts and messages, attaches
 * the stage, creature, trail and caption sprites and hides those that come
 * later. */
void SetupStaffRoll(u8 *self)
{
    int i;
    u32 h;
    u8 *p;
    u32 off;

    FreeStaffRollResources(self);
    InitializeScenePromptControls(self);
    SetRomDirectory(str_Common_ov011);
    h = LoadFile(str_OrderFont16_NFTR_ov011, 0);
    U32(0x24d8) = h;
    NNS_G2dFontInitAuto(self + 0x24dc, h);
    LoadMessageBank(gMessageBank, 0x3a);
    ResetScreenSettings(gScreens);
    G32(0x14) = 2;
    G32(0x13c) = 2;
    G32(0x34) = 2;
    G32(0x15c) = 2;
    G32(0x20) = 1;
    G32(0x30) = 2;
    G32(0x48) = 1;
    G32(0x148) = 1;
    G32(0x158) = 2;
    G32(0x170) = 1;
    G32(0x188) = 4;
    G32(0x64) = 2;
    G32(0x68) = 0;
    G32(0x6c) = 3;
    G32(0x18c) = 2;
    G32(0x190) = 1;
    G32(0x194) = 3;
    G32(0x198) = 0;
    G32(0x10) = 0x11;
    G32(0x138) = 0x1b;
    ApplyDisplaySettings(gScreens);
    SetRomDirectory(str_Menu_Staff);

    LOAD_PAL(0x14, str_StaffrollB_NCLR);
    LOAD_PAL(0x24, str_StaffrollB_NCLR);
    LOAD_PAL(0x18, str_StaffrollO_NCLR);
    LOAD_PAL(0x28, str_StaffrollO_NCLR);

    LoadCharacterGraphicsFile(0x14, str_StaffrollB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x15, str_StaffCopyRightsB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x24, str_StaffrollB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x25, str_StaffBoardB_NCGR, 0, 0);
    LoadCharacterGraphicsFile(0x27, str_StaffEarthB_NCGR, 0, 0);
    LoadObjCharFile(0x10, str_StaffrollO_NCGR_P, 0, 1);
    LoadObjCharFile(0x20, str_StaffrollO_NCGR_P, 0, 1);

    for (i = 0; i < 3; i++) {
        LoadScreenTilemap(self + 0x24e4 + i * 0x14, SetupStaffRoll_data_021e5b7c[i], 0, 0);
        LoadScreenTilemap(self + 0x2520 + i * 0x14, SetupStaffRoll_data_021e5b88[i], 0, 0);
    }

    ResetBackgroundLayers(gBgLayers);
    for (i = 0; i < 8; i++)
        gBgLayers[0x10 + i * 0x14] = 1;
    FillTilemapRange(gMainBg1, 0);
    FillTilemapRange(target_021a0af8, 0);
    FillTilemapRange(target_021a0b0c, 0);
    FillTilemapRange(target_021a0b20, 0);
    FillTilemapRange(gSubBg1, 0);
    FillTilemapRange(target_021a0b48, 0);
    SetTilemapFormatAndSize(gBgLayers, 2, 0);
    SetTilemapFormatAndSize(target_021a0b20, 2, 0);
    SetTilemapFormatAndSize(target_021a0af8, 2, 0);
    SetTilemapFormatAndSize(target_021a0b48, 2, 0);
    CopyWholeTilemap(gBgLayers, 0, self + 0x24e4);
    CopyWholeTilemap(target_021a0b20, 0, self + 0x24e4);
    CopyWholeTilemap(target_021a0af8, 0, self + 0x24f8);
    CopyWholeTilemap(target_021a0b48, 0, self + 0x24f8);
    LoadScreenTilemap(gMainBg1, str_StaffTitle_NSCR, 0, 0);
    LoadScreenTilemap(gSubBg1, str_StaffBoard_NSCR, 0, 0);
    LoadScreenTilemap(gSubBg3, str_StaffEarth_NSCR, 0, 0);

    U32(0x24c8) = LoadCellBankFile(self + 0x24d0, str_Staffroll_NCER, 0);
    U32(0x24cc) = LoadAnimationBankFile(self + 0x24d4, str_Staffroll_NANR, 0);

    MAKE_LIST(0x255c, 0x2634, gStaffPauseButtonLayout, 1);
    MAKE_LIST(0x27a4, 0x287c, gStaffTargetLayout, 0x12);
    MAKE_LIST(0x11f64, 0x1203c, gStaffDigitLayout, 3);
    MAKE_LIST(0x1248c, 0x12564, gStaffStageLayout, 0xb);
    MAKE_LIST(0x13534, 0x1360c, gStaffBoardObjectLayout, 8);
    MAKE_LIST(0x1418c, 0x14264, gStaffPauseLayout, 3);

    for (i = 0; i < 0x50; i++) {
        p = self + 0x4334 + i * 0x170;
        SetSpriteAnimParams(p, U32(0x24d0), U32(0x24d4), 0);
        SetSpriteAnimationIndex(p + 0xc8, 0x25);
        *(u16 *)(p + 0x16c) = 0x18;
        *(s16 *)(p + 0x14) = -0x20;
        *(s16 *)(p + 0x16) = -0x20;
        SetControlVisibility(p, 0);
        AddDisplayChild(self + 0x425c, p);
    }
    for (i = 0; i < 0x18; i++) {
        p = self + 0xb70c + i * 0x170;
        SetSpriteAnimParams(p, U32(0x24d0), U32(0x24d4), 0);
        *(u16 *)(p + 0x16c) = 0x18;
        AddDisplayChild(self + 0xb634, p);
    }
    for (i = 0; i < 0x30; i++) {
        p = self + 0xda64 + i * 0x170;
        SetSpriteAnimParams(p, U32(0x24d0), U32(0x24d4), 0);
        *(u16 *)(p + 0x16c) = 0x18;
        SetControlVisibility(p, 0);
        AddDisplayChild(self + 0xd98c, p);
    }

    ADD_CHILD(0x14790);
    ADD_CHILD(0x1486c);
    ADD_CHILD(0x13534);
    ADD_CHILD(0xb634);
    ADD_CHILD(0x255c);
    ADD_CHILD(0x27a4);
    ADD_CHILD(0x11f64);
    ADD_CHILD(0x425c);
    ADD_CHILD(0x1248c);
    ADD_CHILD(0xd98c);
    ADD_CHILD(0x1418c);
    ADD_CHILD(0x146b4);

    *(u8 **)(self + 0x1470c) = OWNER;
    U8(0x146d5) |= 1;

    for (i = 0; i < 6; i++) {
        p = self + 0x287c;
        SetControlVisibility(p + i * 0x170, 0);
        SetControlVisibility(p + (i + 6) * 0x170, 0);
        SetControlVisibility(p + (i + 12) * 0x170, 0);
    }
    for (i = 0; i < 8; i++)
        SetControlVisibility(self + 0x1360c + i * 0x170, 0);

    HIDE(0x14790);
    HIDE(0x1486c);
    SetControlVisibility(self + 0x12564, 1);
    p = self + 0x12564;
    ((VFn)(*(u32 **)p)[4])(p, 0xa000);
    HIDE(0x126d4);
    HIDE(0x12844);
    HIDE(0x12e04);
    HIDE(0x12f74);
    HIDE(0x130e4);
    HIDE(0x13254);
    HIDE(0x1418c);

    U8(0x14948) = 0;
    U32(0x14964) = 0;
    SetupStaffSection(self);
    U32(0x14950) = 0;
    off = (*(u32 **)self)[-3];
    AdvanceStepSequence(self + 0x1494c, *(u32 *)(self + off + 0x1c));
    InitFallingSceneParticles(self);
    UpdateFallingSceneParticles(self);

    U32(0x15084) = 0x30000;
    G32(0x1f8) = 0x30;
    LoadScreenSoundGroup(gSound, 0x3f);
    PlayMusicOnce(gSound, 0x242);
    StartDisplayFade(self + 0x146b4, 1, 0x10, 1, 1);
    U32(0x14768) = gNoCallback[0];
    U32(0x1476c) = gNoCallback[1];

    for (i = 0; i < 6; i++) {
        p = self + 0x287c + (i + 12) * 0x170 + 0x164;
        *(u16 *)p = (u16)((*(u16 *)p & ~0xf000) | 0x6000);
    }
}
}
