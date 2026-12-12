/* WarioWare D.I.Y. USA ov012 021e545c: scene setup (hand written). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleCreationNameEntryPrompt ov012_021e545c_usa_Function
#define SetAnimationActive target_0200ee2c
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define ShowCreationModePanel target_021e3f2c
#define ApplyTextFieldBuffer target_02037518
#define CreateMicrogamePreviewRuntime target_021e7014
#define GetFreeObjectTileCount target_0203135c
#define SetCreationCapacitySprite target_021e87d4
#define RefreshObjectSlotButtons target_021e8460
#define DrawSongOverviewNotes target_021e8c5c
#define PositionCreationModeTabControls target_021e9280
#define FreeHeapLocked target_0200274c
#define LoadTwoResources target_0200136c
#define LoadFile target_02001304
#define NNS_G2dFontInitAuto target_02089fc4
#define ClearTextFieldTerminator target_020315e4
#define DrawRemappedSpriteText target_02039bd8
#define RefreshCreationModeScreen target_021e9884
#define SetControlPositionAndRefresh target_0200ef44
#define SetupScrollerNoOffset target_0200f388
#define ShowControlWithParams target_02012198
#define PlaySoundEffect target_02005ba4
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
#define CheckFileExistsWhenIdle target_0200604c
#define IsSceneEnabled target_02039dbc
#define StartScreenFadeOnce target_02005f30
#define gMessageBank target_021a2760
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

struct Pair { s32 a; s32 b; };
union Vec { struct { s32 x, y; } p; };

struct Scene {
    u8 pad_27e4[0x27e4 - 0x0];
    u8 f_27e4[4];
    u8 pad_285c[0x285c - 0x27e8];
    u8 f_285c[4];
    u8 pad_920c[0x920c - 0x2860];
    u8 f_920c[4];
    u8 pad_937c[0x937c - 0x9210];
    u8 f_937c[4];
    u8 pad_94ec[0x94ec - 0x9380];
    u8 f_94ec[4];
    u8 pad_cca4[0xcca4 - 0x94f0];
    u8 f_cca4[4];
    u8 pad_cd58[0xcd58 - 0xcca8];
    Vec f_cd58;
    u8 pad_d05c[0xd05c - 0xcd60];
    u8 f_d05c[4];
    u8 pad_d110[0xd110 - 0xd060];
    Vec f_d110;
    u8 pad_d6f4[0xd6f4 - 0xd118];
    u8 f_d6f4[4];
    u8 pad_1dbb4[0x1dbb4 - 0xd6f8];
    u8 f_1dbb4[4];
    u8 pad_1e414[0x1e414 - 0x1dbb8];
    u8 f_1e414[4];
    u8 pad_29ea0[0x29ea0 - 0x1e418];
    s32 f_29ea0;
    u8 f_29ea4[4];
};

extern "C" {
void ShowCreationModePanel(...);
void ApplyTextFieldBuffer(...);
void CreateMicrogamePreviewRuntime(...);
void target_021e7318(...);
s32 GetFreeObjectTileCount(...);
void SetCreationCapacitySprite(...);
void RefreshObjectSlotButtons(...);
void target_021e896c(...);
void DrawSongOverviewNotes(...);
void target_021e914c(...);
void PositionCreationModeTabControls(...);
void FreeHeapLocked();
void LoadTwoResources(void *);
s32 LoadFile(void *, s32);
void NNS_G2dFontInitAuto(void *, s32);
s32 ClearTextFieldTerminator(...);
void DrawRemappedSpriteText(void *, void *, s32, s32, s32, s32);
void RefreshCreationModeScreen(...);
void SetAnimationActive(void *, s32);
void SetControlPositionAndRefresh(void *, s32, s32);
void SetupScrollerNoOffset(void *, s32, s32, s32, Pair);
void SetControlVisibility(void *, s32);
void ShowControlWithParams(...);
void PlaySoundEffect(...);
s32 GetMessageString(...);
void SizePromptToText(...);
void ConfigurePromptWindow_02038514(void *, Pair, Pair);
void CheckFileExistsWhenIdle(...);
s32 IsSceneEnabled(...);
void StartScreenFadeOnce(...);

extern void *target_021cb850;
extern s32 target_021a2ca8;
extern u8 target_021ef320[];
extern u8 target_021ef328[];
extern u8 target_021ecd00[];
extern Pair gNoCallback;
extern u8 target_021a2b66;
extern u8 gMessageBank[];
extern u8 target_020ca010[];

void HandleCreationNameEntryPrompt(Scene *self)
{
    void **gp;
    ShowCreationModePanel(self);
    ApplyTextFieldBuffer(self->f_920c);
    CreateMicrogamePreviewRuntime(self);
    target_021e7318(self);
    gp = &target_021cb850;
    SetCreationCapacitySprite(self, GetFreeObjectTileCount(*gp));
    RefreshObjectSlotButtons(self);
    target_021e896c(self, target_021a2ca8 - 1, 0);
    DrawSongOverviewNotes(self);
    target_021e914c(self);
    PositionCreationModeTabControls(self, 0);
    if (self->f_29ea0 != 0) {
        FreeHeapLocked();
        self->f_29ea0 = 0;
    }
    LoadTwoResources(target_021ef320);
    self->f_29ea0 = LoadFile(target_021ef328, 0);
    NNS_G2dFontInitAuto(self->f_29ea4, self->f_29ea0);
    DrawRemappedSpriteText(self->f_1dbb4, self->f_29ea4, ClearTextFieldTerminator(*gp), 0, 1, 1);
    RefreshCreationModeScreen(self);

    { Vec v; v.p.x = ((Vec *)(target_021ecd00 + 0x2c8))->p.x; v.p.y = ((Vec *)(target_021ecd00 + 0x2c8))->p.y - 0x70; self->f_cd58 = v; }
    { Vec v; v.p.x = ((Vec *)(target_021ecd00 + 0xc8))->p.x; v.p.y = ((Vec *)(target_021ecd00 + 0xc8))->p.y - 0x70; self->f_d110 = v; }
    SetAnimationActive(self->f_cca4, 0);
    SetAnimationActive(self->f_d05c, 0);
    SetControlPositionAndRefresh(self->f_d6f4, 0, 0);
    SetupScrollerNoOffset(self->f_d6f4, 0x48, 8, 0, gNoCallback);
    SetAnimationActive(self->f_d6f4, 1);
    SetControlVisibility(self->f_94ec, target_021a2b66 == 0 ? 1 : 0);
    SetControlVisibility(self->f_937c, target_021a2b66 == 0 ? 1 : 0);
    ShowControlWithParams(self->f_1e414, 1, 0x10, 1, 1);
    PlaySoundEffect(self->f_285c, 0x23);
    {
        s32 r = GetMessageString(gMessageBank, target_021a2ca8 != 0 ? 0xa0004 : 0xa0003);
        SizePromptToText(self, self->f_27e4, r, 0x260, 1, 0xb, 0xc, 0x14);
    }
    ConfigurePromptWindow_02038514(self, gNoCallback, gNoCallback);
    CheckFileExistsWhenIdle(target_020ca010, 0x16);
    if (IsSceneEnabled() != 0)
        StartScreenFadeOnce(target_020ca010, 0x161);
}
}
