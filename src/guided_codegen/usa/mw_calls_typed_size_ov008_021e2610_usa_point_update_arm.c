/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartButtonPressAnimation ov008_021e2610_usa_point_update
#define SetSpriteAnimationIndex target_0200aa2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define IsValidArchiveHeader target_0202da58_a2
#define ClearSaveRecordIfEnabled target_0202878c
#define GetMessageString target_0200c3cc
#define CallIfEnabled target_020075e0_a3
#define ConstructSceneControlBase target_02008c18_a3
#define PushControlAnimationKeyframe target_0200d840_a3
#define SetControlVisibility target_0200ea20_a4
#define SetEntryAnimation target_02011960_a4
#define DrawTileGraphicToLayers target_020169b0_a7
#define ClearAndInitRecord_0203029c target_0203029c_a2
#define CallClearAndInitTrackData target_02031fa4_a2
#define ClearBuffer3800_02032160 target_02032160_a2
#define StartRecordPanelSlide target_021e2464_a4
#define DrawRecordSlotText target_021e2bc4_a3
#define DestructImageBufferC target_02008c44_a6
#define DestructRecordScene target_021de7b8
#define DestructRecordSceneDeleting target_021dea04
#define LoadTwoResources target_0200136c
#define RequestSceneMode target_02002298
#define PlaySoundEffect target_02005ba4
#define FillTilemapRange target_02008e20
#define CopyTilemap target_02008fe0
#define DrawTiledWindow target_0200910c
#define LoadScreenTilemap target_02009380
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define SetAnimationActive target_0200ee2c
#define MoveSpriteToObjectPos target_0200f144
#define InitPreviewDescriptor target_02016854
#define SetRecordSlotHalfword target_0202a3dc
#define CommitSaveWithWorkerSync target_0202c25c
#define MemCopyAsm target_020956d8
#define RefreshSelectedRecordPreview target_021e2d8c
#define UpdateRecordSlotActions target_021e2f18
#define FocusSelectedRecordSlot target_021e3118
#define DrawRecordSlotEntry target_021e3244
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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_0219f920;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021a2d7a;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e5540;
extern M2C_UNK target_021e56e8;
extern M2C_UNK target_021e56f4;
extern M2C_UNK target_021e5b64;
extern M2C_UNK target_021e5c64;
extern M2C_UNK target_021e5da4;
extern M2C_UNK target_021e6064;
extern s32 target_021a2760;
extern s32 target_021a2b94;
extern s32 target_021a2b98;
extern s32 target_021a2bec;
extern s32 target_021a2bf0;
extern s32 target_021a2c34;
extern s32 target_021a2c60;
extern s32 target_021a2d24;
extern s32 target_021e63a4;
extern s32 target_021e6538;
extern s32 target_021e654c;
extern s32 target_021e6560;
extern s8 target_020c0b55;
extern s8 target_020c0b56;
extern s8 target_021a2b67;
extern s8 target_021a2b68;
s32  IsValidArchiveHeader(void *, s32);
s32  target_0202da58_a4(void *, s32, s32, s32);
s32 ClearSaveRecordIfEnabled(void *, void *, s32);
s32 target_0202da58(void *);
s8 * GetMessageString(M2C_UNK *, s32);
void  CallIfEnabled(void *, s32, s32);
void  ConstructSceneControlBase(void *, s32, s32);
void  PushControlAnimationKeyframe(void *, s32, s32);
void  SetControlVisibility(void *, s32, s32, s32);
void  SetEntryAnimation(void *, s32, s32, s32);
void  DrawTileGraphicToLayers(void *, s32, s32, s32, u8, s32, s32);
void  ClearAndInitRecord_0203029c(s32, s32);
void  CallClearAndInitTrackData(M2C_UNK *, s32);
void  ClearBuffer3800_02032160(void *, s32);
void  StartRecordPanelSlide(void *, s32, s32, s32);
void  DrawRecordSlotText(void *, s32, s32);
void  target_021e2bc4_a4(void *, s32, s32, s32);
void *  DestructImageBufferC(void *, s32, s32, s32, s32, s32);
void * target_02008c44(void *);
void * DestructRecordScene(void *);
void * DestructRecordSceneDeleting(void *);
void LoadTwoResources(M2C_UNK *);
void RequestSceneMode(void *, s32);
void PlaySoundEffect(void *, s32);
void target_02008c18(void *);
void FillTilemapRange(void *, u16);
void CopyTilemap(void *, s32, s32, void *);
void DrawTiledWindow(void *, u32, u32, s32, s32, void *);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void SetSpriteAnimationIndex(void *, s16);
void UpdateAnimationTimer(void *);
void SetWidgetPosition(void *, s16, s16);
void SetAnimationActive(void *, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void RestartControlAnimation(void *, u16);
void InitPreviewDescriptor(void *, void *, s32, s16);
void SetRecordSlotHalfword(M2C_UNK *, s32, s32, s16);
void CommitSaveWithWorkerSync(M2C_UNK *);
void MemCopyAsm(void *, u32, u32);
void RefreshSelectedRecordPreview(void *);
void UpdateRecordSlotActions(void *);
void FocusSelectedRecordSlot(void *);
void DrawRecordSlotEntry(void *);

void StartButtonPressAnimation(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s32 temp_r1;

    SetSpriteAnimationIndex(arg0 + 0x25894, 0x7B);
    outgoing_0 = 1;
    MoveWidgetToAbsolutePositionAlt(arg0 + 0x257CC, 0xC8, 0x68, 0x3CU, outgoing_0);
    RestartControlAnimation(arg0 + 0x2593C, 0x3CU);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e5540, s32 *, 0x180);
        point.y = VOL_FIELD(&target_021e5540, s32 *, 0x184) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x259F0)) = point;
    }
}
