/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScriptEditorCursor main_02047a08_usa_recovered_operand
#define SetControlVisibility target_0200ea20
#define ReadScriptBoolean target_0204c52c
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define ShowEditorCursorAt target_02044cb0
#define ConstructWidget_0200dc94 target_0200dc94
#define ResolveScriptVariableOperandS16 target_0204c84c
#define LoadCanvasCharFile target_01ff863c
#define IsMenuStateIdle target_02034e88
#define IsAnimationFinished target_02047940
#define ApplyScriptObjectPosition target_0204c618
#define ResolveScriptVariableOperandS32 target_0204ce94
#define DynamicCast target_020b6384
#define UpdateChildWidgetsWithTime target_0200fef8
#define FX_Sqrt target_0208f6f8
#define GetInputStateByte810 target_020059d8
#define GetInputStateByte811 target_020059e0
#define ExecuteScriptCommand target_0204700c
#define ReleaseImageBuffer target_01ff8364
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define SetSpriteAnimationIndex target_0200aa2c
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetSpriteAnimParams target_020118bc
#define ShowControlWithParams target_02012198
#define AdvanceScriptCommand target_02034ec0
#define SetMenuControlsVisibility target_020463c0
#define ClearTextRowBuffer target_0204645c
#define SetTextRowWindows target_02046700
#define SetScanlineWindowBounds target_0204674c
#define ClampInt_02046814 target_02046814
#define ComputeMenuWindowCoordinates target_02046830
#define RestoreDisplaySettings target_02046a2c
#define UpdateScriptTouchInputAnimation target_0204cfe0
#define DrawPromptWindowFrame target_021ea640
#define OpenScriptTextWindow target_021ebde8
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK ** ConstructWidget_0200dc94(void);
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020c975c;
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_021cc990;
extern M2C_UNK target_021cc998;
extern s32 target_020c0544;
extern s32 target_020c2244;
extern s32 target_020c27c8;
extern s32 target_020c2840;
extern s32 target_020c28ac;
extern s32 target_020c28b8;
s16 ResolveScriptVariableOperandS16(void **, s16 *, u32 *);
s32 LoadCanvasCharFile(void *, M2C_UNK *, s32, s32);
s32 IsMenuStateIdle(void *);
s32 IsAnimationFinished(void *);
s32 ApplyScriptObjectPosition(void);
s32 ResolveScriptVariableOperandS32(void **, s32 *, u32 *);
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
u32 UpdateChildWidgetsWithTime(void);
u32 FX_Sqrt(s32);
u8 GetInputStateByte810(void *);
u8 GetInputStateByte811(void *);
u8 ExecuteScriptCommand(void *, u32);
u8 ReadScriptBoolean(void **, u8 *, u32 *);
u8 ResolveScriptVariableOperandU8(void **, u8 *, u32 *);
void ReleaseImageBuffer(void *);
void LoadTwoResources(M2C_UNK *);
void FreeHeapLocked(void);
void SetSpriteAnimationIndex(void *, s16);
void SetControlVisibility(void *, s32);
void AttachChildToVector_02010eb0(void *, void *);
void SetSpriteAnimParams(void *, s32, s32, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void AdvanceScriptCommand(void *);
void ShowEditorCursorAt(void *, s16, s16);
void SetMenuControlsVisibility(void *, s8, s16, s16);
void ClearTextRowBuffer(void *);
void SetTextRowWindows(void *, s32, s32, u32, u16);
void SetScanlineWindowBounds(void *, s32, s32, s32, u16);
void ClampInt_02046814(s32 *, s32, s32);
void ComputeMenuWindowCoordinates(void *, s32, s32);
void RestoreDisplaySettings(void *);
void UpdateScriptTouchInputAnimation(void *);
void DrawPromptWindowFrame(void *);
void OpenScriptTextWindow(void *, s32);

u8 UpdateScriptEditorCursor(void *arg0) {
    u8 sp1;
    u8 sp0;
    s32 var_r1;
    s32 var_r4;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7;
    void *temp_r1;

    if (M2C_FIELD(arg0, void **, 0x11C) == NULL) {
        return 1U;
    }
    u8 *table = (u8 *)&target_021cc998; sp1 = 0;
    sp0 = 0;
    ReadScriptBoolean((void **) arg0, &sp1, table + 4);
    ResolveScriptVariableOperandU8((void **) arg0, &sp0, table + 0xC);
    var_r1 = 0;
    var_r4 = 0;
    var_r5 = 0;
    var_r6 = 0;
    var_r7 = 0;
    switch (sp0) {
    default:
        break;
    case 0:
        var_r1 = 1;
        var_r4 = 1;
        var_r5 = 1;
        var_r6 = 1;
        var_r7 = 1;
        break;
    case 1:
        var_r1 = 1;
        break;
    case 2:
        var_r4 = 1;
        var_r5 = 1;
        break;
    case 3:
        var_r5 = 1;
        break;
    case 4:
        var_r6 = 1;
        break;
    case 5:
        var_r7 = 1;
        break;
    }
    if (var_r1 != 0) {
        SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x7A8, (s32) sp1);
    }
    if (var_r4 != 0) {
        SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x918, (s32) sp1);
    }
    if (var_r7 != 0) {
        SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0x638, (s32) sp1);
    }
    if (var_r5 != 0) {
        SetControlVisibility(M2C_FIELD(arg0, void **, 0x11C) + 0xA88, (s32) sp1);
    }
    if ((var_r6 != 0) && (sp1 != 0) && (temp_r1 = M2C_FIELD(arg0, void **, 0x120), (temp_r1 != NULL))) {
        ShowEditorCursorAt(M2C_FIELD(arg0, void **, 0x11C), (s16) ((s16) (M2C_FIELD(temp_r1, s16 *, 0x14) + M2C_FIELD(temp_r1, s16 *, 0x38)) + 0x10), (s16) ((s16) (M2C_FIELD(temp_r1, s16 *, 0x16) + M2C_FIELD(temp_r1, s16 *, 0x3A)) - 0x10));
    }
    return 1U;
}
