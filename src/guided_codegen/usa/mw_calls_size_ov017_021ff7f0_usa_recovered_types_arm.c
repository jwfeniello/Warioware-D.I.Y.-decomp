/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsGraphicsToolUnlocked ov017_021ff7f0_usa_recovered_types
#define LoadTwoResources target_0200136c
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define SetSpriteAnimationIndex target_0200aa2c
#define SeekControlAnimationToEnd target_0200e360
#define SetControlVisibility target_0200ea20
#define SetAnimationCallback target_0200ee5c
#define SetControlPositionAndRefresh target_0200ef44
#define MoveControlToControl target_0200ef78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define ClearTopScreenTilemap target_02038c68
#define DestructGraphicsEditorPanel_021f6b84 target_021f6b84
#define DeletingDestructGraphicsEditorPanel_021f6fd0 target_021f6fd0
#define RefreshSelectedObjectAnimationInfo target_021f7424
#define UpdateGraphicsEditorScene target_021f74ac
#define CallMember38Virtual08B_021f75ac target_021f75ac
#define TransitionEditorMode target_02204984
#define IsObjectSlotUsed target_02030964
#define _s32_div_f target_020b3f68
#define CheckEditorLessonObjectives target_02206ca4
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


 LoadTwoResources();
 FillTilemapRange();
 LoadScreenTilemap();
 SetSpriteAnimationIndex();
 SeekControlAnimationToEnd();
 SetControlVisibility();
 SetAnimationCallback();
 SetControlPositionAndRefresh();
 MoveControlToControl();
 MoveWidgetToAbsolutePositionAlt();
 SetEntryAnimation();
 ClearTopScreenTilemap();
 DestructGraphicsEditorPanel_021f6b84();
 DeletingDestructGraphicsEditorPanel_021f6fd0();
 RefreshSelectedObjectAnimationInfo();
 UpdateGraphicsEditorScene();
 CallMember38Virtual08B_021f75ac();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02202600;
extern M2C_UNK target_0220328c;
extern M2C_UNK target_02203544;
extern M2C_UNK target_02203704;
extern M2C_UNK target_02203944;
extern M2C_UNK target_02203d04;
extern M2C_UNK target_02204184;
extern M2C_UNK TransitionEditorMode;
extern M2C_UNK target_02205524;
extern M2C_UNK target_02205874;
extern M2C_UNK target_02205be4;
extern M2C_UNK target_02205da4;
extern M2C_UNK target_02206024;
extern M2C_UNK target_02206424;
extern s32 IsObjectSlotUsed();
extern s32 _s32_div_f();
extern s32 target_021a2ba4;
extern s32 target_021a2c24;
extern s32 target_021a2c64;
extern s32 CheckEditorLessonObjectives;

s32 IsGraphicsToolUnlocked(s32 arg0, s32 arg1, s32 arg2) {
    if (target_021a2c24 == 0) {
        return 0;
    }
    if (target_021a2c24 == 1) {
        return 1;
    }
    if (M2C_FIELD((M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + arg1), u8 *, 0xB8FC) != 0) {
        return 1;
    }
    if (M2C_FIELD(((u8 *)(M2C_FIELD(&target_021cad24, s32 *, 0xB2C) + (arg1 * 4)) + arg2), u8 *, 0xB90B) != 0) {
        return 1;
    }
    return 0;
}
