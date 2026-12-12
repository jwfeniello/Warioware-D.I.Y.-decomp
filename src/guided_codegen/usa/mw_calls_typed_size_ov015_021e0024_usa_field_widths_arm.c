/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleRuleFrameSizeButton ov015_021e0024_usa_field_widths
#define GetRuleFrameSizeCategory target_021e19c0
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define DrawRuleBackgroundPreview target_021e1088
#define UpdateRuleFrameControlVisibility target_021e1954
#define LookupModeTableA target_0202d284_a4
#define IsSceneRecordSlotFree target_02030b08_a3
#define ClearSceneFlagIfAllowed target_0202ed64
#define CopyObjectFrameTiles target_0202fd88
#define RenderRulePreviewLayers target_021e1860_a2
#define GetRuleFrameEntry target_021e1a2c
#define GetBoundedSceneEditorEntry target_021e1a48
#define RequestSceneMode target_02002298
#define CopyObjectFrameTileRegion target_0202cfec
#define MarkRuleFrameSelected target_020307e8
#define RefreshRuleFrameIcons target_021e13f8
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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_021e3040;
extern s32 *target_021cb850;
extern s32 target_020c0b68;
extern s32 target_020c0b6c;
extern s32 target_021a2b8c;
extern s32 target_021a2bbc;
extern s32 target_021a2bc0;
extern s32 target_021a2bc4;
extern s32 target_021a2bcc;
extern s32 target_021a2c84;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
extern s32 target_021a2c94;
extern s8 target_021a2b63;
s32  LookupModeTableA(s32, s32, s32, s32);
s32  IsSceneRecordSlotFree(void *, s32, s32);
s32 ClearSceneFlagIfAllowed();
s32 CopyObjectFrameTiles();
u32 GetRuleFrameSizeCategory();
void  RenderRulePreviewLayers(s32, s32);
void * GetRuleFrameEntry();
void * GetBoundedSceneEditorEntry();
void RequestSceneMode();
void PlaySoundEffect();
void SetSpriteAnimationIndex();
void SetAnimationCallback();
void MoveWidgetToAbsolutePositionAlt();
void CopyObjectFrameTileRegion();
void MarkRuleFrameSelected();
void DrawRuleBackgroundPreview();
void RefreshRuleFrameIcons();
void UpdateRuleFrameControlVisibility();

void HandleRuleFrameSizeButton(void *arg0, void *arg1) {
    Copy2 local_4_2;
    u8 outgoing_0;


    s32 temp_r1;

    temp_r1 = M2C_FIELD(arg1, u8 *, 0xBC) - 1;
    if (target_020c0b68 != temp_r1) {
        target_020c0b68 = temp_r1;
        SetSpriteAnimationIndex(arg0 + 0x156C4, (s16) (GetRuleFrameSizeCategory(arg0, temp_r1) + 0x45));
        outgoing_0 = 4;
        MoveWidgetToAbsolutePositionAlt(arg0 + 0x155FC, M2C_FIELD(arg1, s16 *, 0x14), (s32) M2C_FIELD(arg1, s16 *, 0x16), 8U, outgoing_0);
        DrawRuleBackgroundPreview(arg0);
        local_4_2=M2C_FIELD(&target_021e3040,const Copy2 *,0x78);
        local_4_2.word[1]-=0x70;
        SetAnimationCallback(arg0 + 0x13A6C, 0, local_4_2);
        UpdateRuleFrameControlVisibility(arg0);
        PlaySoundEffect(arg0 + 0x125AC, 0xE);
    }
}
