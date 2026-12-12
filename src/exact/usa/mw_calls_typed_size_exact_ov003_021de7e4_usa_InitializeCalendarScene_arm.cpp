/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeCalendarScene ov003_021de7e4_usa_InitializeCalendarScene
#define SetControlVisibility target_0200ea20
#define AttachChildToVector_02010eb0 target_02010eb0
#define LoadScreenTilemap target_02009380
#define SetEntryAnimation target_02011960
#define LoadCharacterGraphicsFile target_020088e0
#define LoadSceneCharResource target_0200aff0
#define FreeHeapLocked target_0200274c
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimationIndex target_0200aa2c
#define ShutdownCalendarScene target_021def6c
#define InitializeScenePromptControls target_02035678
#define LoadMessageBank target_0200c2e0
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define LoadTwoResources target_0200136c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define ResetBackgroundLayers target_02009b20
#define ReloadBackgroundPalettes target_02009b8c
#define FillTilemapRange target_02008e20
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define InitSceneFadeAnimation target_02039948
#define HideControlAndRefresh target_02045e50
#define ShowControlWithParams target_02012198
#define CallLoadCanvasTextScreen target_02043688
#define SetBackgroundControlValue target_02043aa0
#define InitCalendarCursorPosition target_021defdc
#define DrawCalendarMessages target_021df3c0
#define CommitSaveWithWorkerSync target_0202c25c
#define GetLatestDate target_0202d3c4
#define GetDateTimeFields target_0200131c
#define CheckFileExistsWhenIdle target_0200604c
#define StartScreenFadeOnce target_02005f30
#define Thunk_DestructSceneDeleting_ov010_021e0040 target_021e0040
#define ScrollPanelUp target_021e007c
#define InitSceneWithArgs_021dfdac target_021dfdac
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
void ShutdownCalendarScene(u8 *self);
void InitializeScenePromptControls(u8 *self);
void LoadMessageBank(u8 *p, int v);
void DestructSceneBase(u8 *p);
void ApplyDisplaySettings(u8 *p);
void LoadTwoResources(u8 *p);
int GetSpriteShapeSizeIndex(int v);
void LoadSceneResourceDefault(u8 *p, u8 *q, int v);
void LoadCharacterGraphicsFile(int a, u8 *p, int b, int c);
void LoadSceneCharResource(int a, u8 *p, int b, int c);
void ResetBackgroundLayers(u8 *p);
void ReloadBackgroundPalettes(u8 *p);
void LoadScreenTilemap(u8 *p, u8 *q, int a, int b);
void FillTilemapRange(u8 *p, int v);
void FreeHeapLocked(void *p);
void *LoadAndRegisterPaletteFile(u8 *p, u8 *q, int v);
void *LoadAndRegisterTextureFile(u8 *p, u8 *q, int v);
void AttachSpriteWidgetToVector(u8 *a, u8 *b, u8 *c, int n, u8 *owner, u32 x, u32 y, int z);
void InitSceneFadeAnimation(u8 *p);
void SetControlVisibility(u8 *p, int v);
void AttachChildToVector_02010eb0(u8 *a, u8 *b);
void HideControlAndRefresh(u8 *p);
void ShowControlWithParams(u8 *p, int a, int b, int c, int d);
void CallLoadCanvasTextScreen(u8 *p);
void SetBackgroundControlValue(u8 *p, int v);
void SetEntryAnimation(u8 *p, int a, int b);
void InitCalendarCursorPosition(u8 *self);
void DrawCalendarMessages(u8 *self);
void CommitSaveWithWorkerSync(u8 *save);
int GetLatestDate(void);
void GetDateTimeFields(int day, u32 *year, u32 *month, u32 *mday, u32 *wday);
void SetSpriteAnimationIndex(u8 *p, s16 v);
void CheckFileExistsWhenIdle(u8 *p, int v);
void StartScreenFadeOnce(u8 *p, int v);

extern u8 target_021a2d24[];
extern u8 target_021a2760[];
extern u8 target_020c94f4[];
extern u8 target_021dffe8[];
extern u8 target_021a0a6c[];
extern u8 target_021dfff4[];
extern u8 target_021e0004[];
extern u8 target_021e0010[];
extern u8 target_021e0020[];
extern u8 target_021e0030[];
extern u8 target_021a0ad0[];
extern u8 Thunk_DestructSceneDeleting_ov010_021e0040[];
extern u8 target_021e0050[];
extern u8 target_021a0b20[];
extern u8 target_021e0068[];
extern u8 target_021a0b48[];
extern u8 ScrollPanelUp[];
extern u8 target_021e0088[];
extern u8 target_021dfda8[];
extern u8 target_021df570[];
extern const u32 target_020bfc00[];
extern s32 target_021a2cbc;
extern u8 target_021dfdaa[];
extern u8 InitSceneWithArgs_021dfdac[];
extern u8 target_021a4d24[];
extern u32 target_021a5850;
struct Sys { u8 pad[0xb08]; u8 dirty; }; extern Sys target_021cad24;
extern u8 target_020ca010[];
}

#define SAVE target_021a2d24
#define B(off) (*(u8 *)(self + (off)))
#define H(off) (*(s16 *)(self + (off)))
#define W(off) (*(u32 *)(self + (off)))

struct OwnerPad { u8 pad[0x38]; };
struct OwnerBase { u8 x; };
struct OwnerSelf : OwnerPad, OwnerBase {};
#define OWNER ((u8 *)static_cast<OwnerBase *>((OwnerSelf *)self))
#define LOAD_ANIM(id, data) LoadSceneResourceDefault(target_021a0a6c + GetSpriteShapeSizeIndex(id) * 12, data, 0)
#define DIGIT(off, v) SetSpriteAnimationIndex(self + (off), (s16)((v) + 0x38))
#define MODE B(0x4c64)
#define SEL target_021a2cbc

extern "C" void InitializeCalendarScene(u8 *self)
{
    int i;
    u32 year, month, mday, wday;

    MODE = 1;
    if (SAVE[0x6b6] == 0 && SAVE[0x6b7] == 0 && SAVE[0x6b8] == 0)
        MODE = 0;

    ShutdownCalendarScene(self);
    InitializeScenePromptControls(self);
    LoadMessageBank(target_021a2760, 0x22);
    DestructSceneBase(target_020c94f4);
    *(u32 *)(target_020c94f4 + 0x10) = 0x11;
    *(u32 *)(target_020c94f4 + 0x138) = 0x15;
    *(u32 *)(target_020c94f4 + 0x170) = 3;
    *(u32 *)(target_020c94f4 + 0x18c) = 2;
    *(u32 *)(target_020c94f4 + 0x194) = 0;
    ApplyDisplaySettings(target_020c94f4);
    LoadTwoResources(target_021dffe8);

    LOAD_ANIM(0x14, target_021dfff4);
    LOAD_ANIM(0x24, target_021dfff4);
    LOAD_ANIM(0x18, target_021e0004);
    LOAD_ANIM(0x28, target_021e0004);
    LoadCharacterGraphicsFile(0x14, target_021e0010, 0, 1);
    LoadCharacterGraphicsFile(0x24, target_021e0020, 0, 1);
    LoadSceneCharResource(0x10, target_021e0030, 0, 1);
    LoadSceneCharResource(0x20, target_021e0030, 0, 1);

    ResetBackgroundLayers(target_021a0ad0);
    ReloadBackgroundPalettes(target_021a0ad0);
    if (MODE)
        LoadScreenTilemap(target_021a0ad0, Thunk_DestructSceneDeleting_ov010_021e0040, 0, 0);
    else
        LoadScreenTilemap(target_021a0ad0, target_021e0050, 0, 0);
    LoadScreenTilemap(target_021a0b20, target_021e0068, 0, 0);
    FillTilemapRange(target_021a0b48, 0);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x88] = 1;

    if (W(0x24c8)) {
        FreeHeapLocked((void *)W(0x24c8));
        W(0x24c8) = 0;
    }
    if (W(0x24cc)) {
        FreeHeapLocked((void *)W(0x24cc));
        W(0x24cc) = 0;
    }
    W(0x24c8) = (u32)LoadAndRegisterPaletteFile(self + 0x24d0, ScrollPanelUp, 0);
    W(0x24cc) = (u32)LoadAndRegisterTextureFile(self + 0x24d4, target_021e0088, 0);

    AttachSpriteWidgetToVector(self + 0x24d8, self + 0x25b0, target_021dfda8, 9, OWNER, W(0x24d0), W(0x24d4), 0);
    AttachSpriteWidgetToVector(self + 0x32a0, self + 0x3378, target_021df570, 0xe, OWNER, W(0x24d0), W(0x24d4), 0);

    W(0x32f8) = (u32)OWNER;
    InitSceneFadeAnimation(self + 0x34e8);
    SetControlVisibility(self + 0x3658, 0);
    AttachChildToVector_02010eb0(self + 0x38, self + 0x24d8);
    AttachChildToVector_02010eb0(self + 0x38, self + 0x32a0);
    HideControlAndRefresh(self + 0x4874);
    W(0x48cc) = (u32)OWNER;
    AttachChildToVector_02010eb0(self + 0x38, self + 0x4874);
    W(0x47f0) = (u32)OWNER;
    B(0x47b9) = (B(0x47b9) & ~1) | 1;
    AttachChildToVector_02010eb0(self + 0x38, self + 0x4798);
    ShowControlWithParams(self + 0x4798, 1, 0x10, 1, 1);

    W(0x484c) = target_020bfc00[0];
    W(0x4850) = target_020bfc00[1];
    if (MODE == 0)
        B(0x24b5) = 1;
    CallLoadCanvasTextScreen(self + 0x23e8);
    SetBackgroundControlValue(self + 0x23e8, 0x18);

    if (MODE == 0) {
        SetControlVisibility(self + 0x34e8, 0);
        SetControlVisibility(self + 0x3378, 0);
        SetControlVisibility(self + 0x25b0, 0);
        SetControlVisibility(self + 0x2a00, 0);
        if (SEL == 0)
            SEL = 1;
    }

    H(0x2e64) = *(s16 *)(target_021dfdaa + SEL * 64);
    H(0x2e66) = *(s16 *)(InitSceneWithArgs_021dfdac + SEL * 64);
    SetEntryAnimation(self + 0x2e50, SEL, 0);
    for (i = 0; i < 3; i++) {
        if (i == SEL)
            SetEntryAnimation(self + 0x25b0 + (i + 3) * 0x170, 0, 1);
        else
            SetEntryAnimation(self + 0x25b0 + (i + 3) * 0x170, 0, 0);
    }

    if (MODE == 0 && (*(u32 *)(target_021a4d24 + 0xb2c) & 0x40000) == 0) {
        *(u32 *)(target_021a4d24 + 0xb2c) |= 0x40000;
        target_021cad24.dirty = 1;
        InitCalendarCursorPosition(self);
    } else {
        DrawCalendarMessages(self);
    }

    if (target_021cad24.dirty)
        CommitSaveWithWorkerSync(SAVE);

    GetDateTimeFields(GetLatestDate(), &year, &month, &mday, &wday);
    year += 2000;
    DIGIT(0x3b70, year / 1000);
    DIGIT(0x3ce0, year % 1000 / 100);
    DIGIT(0x3e50, year % 100 / 10);
    DIGIT(0x3fc0, year % 10);
    if (month < 10)
        SetControlVisibility(self + 0x4068, 0);
    DIGIT(0x42a0, month % 10);
    if (mday < 10)
        SetControlVisibility(self + 0x4348, 0);
    DIGIT(0x4410, mday / 10);
    DIGIT(0x4580, mday % 10);
    SetSpriteAnimationIndex(self + 0x46f0, (s16)(wday + 0x42));

    CheckFileExistsWhenIdle(target_020ca010, 0x15);
    StartScreenFadeOnce(target_020ca010, 0x150);
}
