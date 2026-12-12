/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowMenuControlWithSoundMode5 ov004_021e8014_usa_point_update
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define PlaySoundEffect target_02005ba4
#define ResetMenuSoundState target_02005f8c
#define SetControlVisibility target_0200ea20
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define MoveSpriteToObjectPos target_0200f144
#define SetMenuSlotHalfword target_0202a434
#define CommitSaveWithWorkerSync target_0202c25c
#define SetSelectedItemFlag target_021e4c04
#define SetupMenuSlotSprite target_021e5a4c
#define DrawMenuRecordPage target_021e5d04
#define StartFadeAndSetCursor_021e6990 target_021e6990
#define GetMenuSlotValue target_021e7c00
#define IncrementPageIndexClamped target_021ea244
#define DecrementCounter_021ea278 target_021ea278
#define SetSceneSettingValue_0B5A_2B7A target_021ea444
#define GetSceneSelectionIndex_021ea4b8 target_021ea4b8
#define GetSceneSelectionIndex_021ea560 target_021ea560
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
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021ea6dc;
extern M2C_UNK target_021eb480;
extern s16 target_021a2b76;
extern s32 PlaySoundEffect();
extern s32 ResetMenuSoundState();
extern s32 SetControlVisibility();
extern s32 MoveWidgetToAbsolutePositionAlt();
extern s32 MoveSpriteToObjectPos();
extern s32 ShowControlWithParams();
extern s32 SetMenuSlotHalfword();
extern s32 CommitSaveWithWorkerSync();
extern s32 ActivateButtonAndPlaySound();
extern s32 target_021e4764();
extern s32 SetSelectedItemFlag();
extern s32 SetupMenuSlotSprite();
extern s32 DrawMenuRecordPage();
extern s32 StartFadeAndSetCursor_021e6990();
extern s32 GetMenuSlotValue();
extern s32 IncrementPageIndexClamped();
extern s32 DecrementCounter_021ea278();
extern s32 SetSceneSettingValue_0B5A_2B7A();
extern s32 GetSceneSelectionIndex_021ea4b8();
extern s32 GetSceneSelectionIndex_021ea560();
extern u8 target_021a2b5d;

void ShowMenuControlWithSoundMode5(void *arg0, void *arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r1;

    if (VOL_FIELD(arg0, s32 *, 0x2B44) == 0) {
        VOL_FIELD(arg0, s8 *, 0x23A9C) = 5;
        outgoing_0 = 0;
        ActivateButtonAndPlaySound((s32) arg0, arg1, 0U, 1, outgoing_0);
        outgoing_0 = 1;
        ShowControlWithParams((s32) (arg0 + 0x239E0), 2, 0x10, 1, (s8) outgoing_0);
        {
            struct Point { s32 x, y; } point;
            point.x = VOL_FIELD(&target_021eb480, s32 *, 0x400);
            point.y = VOL_FIELD(&target_021eb480, s32 *, 0x404) - 0x70;
            *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x23A94)) = point;
        }
    }
}
