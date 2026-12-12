/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowShopRecordResultPrompt ov002_021e4448_usa_point_update
#define PlaySoundEffect target_02005ba4
#define ShowControlWithParams target_02012198
#define SaveRecordAndUpdateControls target_020400f8
#define GetTransferContext_020263b8 target_020263b8
#define MemFill32_0209561c target_0209561c
#define strcpy target_020ab428
#define Call_QueueWorkerCommand1 target_02026814
#define IsValidArchiveHeader target_0202da58
#define GetObjectAnimationByte15 target_020310a4
#define GetObjectAnimationByte16 target_02031458
#define ResolveScriptVariableOperandS32 target_0204ce94
#define FS_OpenFile target_02098d78
#define FileResetSeekState target_02098dc0
#define _s32_div_f target_020b3f68
#define RuntimeU32Div target_020b4174
#define GetMessageString target_0200c3cc
#define SeekControlAnimationToEnd target_0200e360
#define Strlen_020ab40c target_020ab40c
#define GetCappedSceneCounter target_021f08d0
#define DecodeBase64 target_022141e4
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define GetScriptVariableSlot target_02048db8
#define ApplySpriteOnce target_02005bbc
#define StopSoundHandle_02005be0 target_02005be0
#define ResetMenuSoundState target_02005f8c
#define SetSpriteAnimationIndex target_0200aa2c
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define SetControlVisibility target_0200ea20
#define UpdateObjectAnimationRecord target_02033140
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptWindow_020386ec target_020386ec
#define SetSelectionPromptLayout target_02038880
#define GX_SetGraphicsMode target_0208fdc8
#define SetSubBgMode target_0208fe30
#define G2x_SetBGyAffine_ target_02091324
#define MI_StopDma target_0209528c
#define InitFileHandle target_02098a98
#define OpenRecordSlotPicker target_021e0ae8
#define ConfigureSceneDisplayControls target_021e296c
#define InitializeSceneSelectionWidgets target_021e2abc
#define UpdateSceneSelectionPalette target_021e3268
#define UpdateSceneSelectionWidget target_021e3358
#define RefreshScenePaletteWidgets target_021e3684
#define UpdateScenePaletteButton target_021e37c4
#define OpenTextPreviewEditor target_021e3dec
#define ConfigureSceneDisplayWindow target_021e4064
#define ClampInt_021e4664 target_021e4664
#define AnimateEntryScoreWidget target_021e65f4
#define DisplayMenuStatRows target_021ea950
#define DisplayMenuRecordStats target_021eab08
#define WriteCanvasToEditTarget target_021f51f4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)


M2C_UNK * GetTransferContext_020263b8(void);
M2C_UNK MemFill32_0209561c();
M2C_UNK strcpy();
M2C_UNK target_0223b89c();
M2C_UNK target_0223b8b4();
M2C_UNK target_022433a8();
M2C_UNK target_02243454();
M2C_UNK target_02245f68();
extern M2C_UNK target_020b7d60;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021cc998;
extern M2C_UNK target_021e17a0;
extern M2C_UNK target_021ef7c0;
extern M2C_UNK target_02202600;
extern M2C_UNK target_02203b08;
extern M2C_UNK target_02203b68;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_0224ebe2;
extern M2C_UNK target_0224f604;
extern M2C_UNK target_0224f644;
extern M2C_UNK target_0224f664;
extern M2C_UNK target_0224f684;
extern M2C_UNK target_0224f6a0;
extern M2C_UNK target_02252a08;
extern M2C_UNK target_0225574c;
extern M2C_UNK target_0225584c;
extern s32 target_020c0b64;
extern s32 target_021a2760;
extern s32 target_021a2c04;
extern s32 target_021a2c28;
extern s32 target_021a2c60;
extern s32 target_021a2ca0;
extern s32 target_021a2d24;
extern s32 target_021a5d24;
extern s32 target_021b5d24;
extern s32 target_021cc990;
extern s32 target_02203b80;
extern s32 target_0224606c();
extern s32 target_022460c8();
extern s8 target_02256294;
extern u16 *target_022557c0;
extern u32 target_021a2c94;
extern u64 target_020b4174_pair();
extern u8 target_021a2b6e;
extern void *target_021a2b90;
s32 Call_QueueWorkerCommand1(s32, M2C_UNK *, void *, s32, u8 *);
s32 IsValidArchiveHeader(void *);
s32 GetObjectAnimationByte15(s32, s32, s32);
s32 GetObjectAnimationByte16(s32, s32, s32);
s32 ResolveScriptVariableOperandS32(void **, s32 *, u32 *);
s32 target_0205db20();
s32 target_0205dcb0();
s32 FS_OpenFile(M2C_UNK *, s32);
s32 FileResetSeekState(M2C_UNK *);
s32 target_020a1f60(M2C_UNK *, s32 *, u32);
s32 target_020a2450(void *, void *);
s32 _s32_div_f(s32, s32);
s32 RuntimeU32Div(s32, s32);
s32 target_02218df8();
s32 target_02245634();
s32 target_02245f50();
s32 target_02245f94();
s32 target_02246fc0(void *, s32 *);
s32 target_022471a4(void *, s32, s8 *, s32, s32);
s8 * GetMessageString(M2C_UNK *, s32);
s8 * target_022123ec();
u32 SeekControlAnimationToEnd(void *);
u32 target_0208f7e8();
u32 target_020a1ee0(M2C_UNK *);
u32 Strlen_020ab40c();
u32 GetCappedSceneCounter(s32);
u32 DecodeBase64();
u8 ResolveScriptVariableOperandU8(void **, u8 *, u32 *);
void * GetScriptVariableSlot(M2C_UNK *, u32);
void * target_02218530();
void PlaySoundEffect(void *, s32);
void ApplySpriteOnce(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void ResetMenuSoundState(void *, s32);
void SetSpriteAnimationIndex(void *, s16);
void StartWidgetMotionDefault(s16, u8, s32, s32, s32, s32);
void UpdateAnimationTimer(void *);
void SetControlVisibility(void *, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void UpdateObjectAnimationRecord(void *);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void ConfigurePromptWindow_020386ec(void *, void *, s32, s32);
void SetSelectionPromptLayout(void *, s16, s16, u16, u16, s16, s16, u16, u16, void *, s32, s32, s32, s32, s32, s32, s16);
void SaveRecordAndUpdateControls(void *);
void GX_SetGraphicsMode(u16, s32, s32);
void SetSubBgMode(s32);
void G2x_SetBGyAffine_(void *, void *, s32, s32, s32, s32);
void MI_StopDma(s32);
void InitFileHandle(M2C_UNK *);
void target_021defd8(void *);
void OpenRecordSlotPicker(void *);
void ConfigureSceneDisplayControls(void *);
void InitializeSceneSelectionWidgets(s32);
void UpdateSceneSelectionPalette(void *, s32);
void UpdateSceneSelectionWidget(void *, s32);
void RefreshScenePaletteWidgets(void *, s32);
void UpdateScenePaletteButton(void *, s32);
void OpenTextPreviewEditor(void *);
void ConfigureSceneDisplayWindow(void *, u32);
void ClampInt_021e4664(s32 *, s32, s32);
void AnimateEntryScoreWidget(void *, s32);
void DisplayMenuStatRows(void *, M2C_UNK *);
void DisplayMenuRecordStats(void *, M2C_UNK *);
void WriteCanvasToEditTarget(void *);
void target_02236414();
void target_022365b0();
void target_02236a88();
void target_022472a0(s8 *, s8 *);

void ShowShopRecordResultPrompt(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s32 temp_r1;

    PlaySoundEffect(arg0 + 0x120, 9);
    M2C_FIELD(arg0, u8 *, 0x59) = (u8) ((M2C_FIELD(arg0, u8 *, 0x59) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) | 0x80);
    SaveRecordAndUpdateControls(arg0 + 0x18128);
    outgoing_0 = 1;
    ShowControlWithParams(arg0 + 0x2208C, 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_021ef7c0, s32 *, 0x2A8);
        point.y = M2C_FIELD(&target_021ef7c0, s32 *, 0x2AC) - 0x70;
        *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0x22140)) = point;
    }
}
