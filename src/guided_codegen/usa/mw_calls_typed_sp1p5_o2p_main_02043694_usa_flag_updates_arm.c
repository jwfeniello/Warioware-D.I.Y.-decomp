/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCanvasTextScreen main_02043694_usa_flag_updates
#define LoadScreenTilemap target_02009380
#define InitCanvasSurface target_01ff82f0
#define ReleaseImageBuffer target_01ff8364
#define CopyTilesWithDefault target_01ff87cc
#define LoadTwoResources target_0200136c
#define LoadCharacterGraphicsFile target_020088e0
#define ReleaseTileBuffer target_02008dec
#define SetRect_0203734c target_0203734c
#define DrawTextDefaultFont target_0208b098
#define GetAbsoluteY target_0200eeec
#define GetSpriteTileNumber target_0200aa84
#define LinearInterpolate target_0200c4b8
#define DestructWidget_02012898 target_02012898
#define ExpandTextMarkers target_0200c084
#define MeasureMessageWidth target_02042fa0
#define ConstructMenuControlBase target_0200fe84
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define ResetMessageScrollState target_02045c94
#define ConstructImageBuffer target_01ff81c4
#define UploadSpriteTilesToVram target_020087c8
#define InitTextStringBuffer target_0200c034
#define SetMessageArg target_0200c250
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define PushWidgetKeyframes target_0200d91c
#define PushScenePanelKeyframes target_0200da28
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetSpriteAnimParams target_020118bc
#define InitWidgetGroupCanvas target_0204436c
#define UpdateMessageScrollPosition target_02044bfc
#define FlushPendingStreamIfNeeded target_02044db0
#define UploadSpriteFrame target_02045a08
#define FillScenePanelCanvasRows target_02045a5c
#define ComputeMessageScrollPosition target_02045c58
#define ConstructArrayElements target_020b5f70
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
extern M2C_UNK target_020b8118;
extern M2C_UNK target_020b8158;
extern M2C_UNK target_020b8198;
extern M2C_UNK target_020b81d8;
extern M2C_UNK target_020b8218;
extern M2C_UNK target_020b8258;
extern M2C_UNK target_020b82d8;
extern M2C_UNK target_020c210c;
extern M2C_UNK target_021a2d5f;
extern s32 target_020c2164;
extern s32 target_020c21b0;
extern s32 target_020c21bc;
extern s32 target_020c21d0;
extern s32 target_020c21e4;
extern s32 target_021a0a38;
s16 GetAbsoluteY(void *);
s32 GetSpriteTileNumber(void *);
s32 LinearInterpolate(s32, s32, s32, s32, s32);
s32 DestructWidget_02012898(void *);
s8 * ExpandTextMarkers(void *, s8 *);
u32 MeasureMessageWidth(u8 *, s32);
void * ConstructMenuControlBase(void);
void * ConstructMenuControlBaseB(void *);
void * ConstructWidgetList_02011758(void *);
void * ResetMessageScrollState(void *);
void ConstructImageBuffer(void *);
void InitCanvasSurface(void *, s32, u32);
void ReleaseImageBuffer(void *);
void CopyTilesWithDefault(void *, s32, s32);
void LoadTwoResources(M2C_UNK *);
void UploadSpriteTilesToVram(s32, s32, s32, s32, u32 *);
void LoadCharacterGraphicsFile(s32, M2C_UNK *, s32, s32);
void ReleaseTileBuffer(void *);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void InitTextStringBuffer(void *);
void SetMessageArg(void *, s32, s32);
void StartWidgetMotionDefault(s16, u8, s32, s32, s32, s32);
void UpdateAnimationTimer(void *);
void PushWidgetKeyframes(void *, s32);
void PushScenePanelKeyframes(void *, s32, u32);
void SetWidgetPosition(void *, s16, s16);
void SetControlVisibility(void *, s32);
void SetControlPositionAndRefresh(void *, s16, s16);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void SetSpriteAnimParams(void *, s32, s32, s32);
void SetRect_0203734c(M2C_UNK *, M2C_UNK *, M2C_UNK *, s32, s32);
void InitWidgetGroupCanvas(void *);
void UpdateMessageScrollPosition(void *);
void FlushPendingStreamIfNeeded(void *);
void UploadSpriteFrame(void *, u8, u8);
void FillScenePanelCanvasRows(void *, u8, u32);
void ComputeMessageScrollPosition(void *);
void DrawTextDefaultFont(M2C_UNK *, s32, s32, s32, s32);
void ConstructArrayElements(void *, s32, s32, void *, void *);

void LoadCanvasTextScreen(void *arg0) {
    s32 var_r4;

    ReleaseImageBuffer(arg0);
    ReleaseTileBuffer(arg0 + 0x28);
    LoadTwoResources(&target_020c21b0);
    if (M2C_FIELD(arg0, u8 *, 0xCD) == 0) {
        LoadScreenTilemap(arg0 + 0x28, &target_020c21bc, 0, 0);
    } else {
        LoadScreenTilemap(arg0 + 0x28, &target_020c21d0, 0, 0);
    }
    M2C_FIELD(arg0, s32 *, 0xBC) = 0;
    M2C_FIELD(arg0, s8 *, 0xC5) = 0;
    var_r4 = 0x17;
    {M2C_FIELD(arg0, u8 *, 0xCC) &= ~1;M2C_FIELD(arg0, u8 *, 0xCC) = M2C_FIELD(arg0, u8 *, 0xCC) | 2;}
    if (M2C_FIELD(arg0, u8 *, 0xCD) != 0) {
        var_r4 = 0x1E;
    }
    InitCanvasSurface(arg0, var_r4, 3U);
    LoadCharacterGraphicsFile(0x26, &target_020c21e4, 0, 0);
    DrawTextDefaultFont(arg0 + 0x3C, M2C_FIELD(arg0, s32 *, 4), var_r4, 3, 4);
    SetRect_0203734c(arg0 + 0x54, arg0 + 0x3C, &target_021a0a38, 0, 4);
    CopyTilesWithDefault(arg0, 0x26, 0x200);
}
