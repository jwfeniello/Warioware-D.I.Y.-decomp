/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearRecordSlot ov014_021e2554_usa_cache_types
#define MemFill32 target_02095568
#define GetRecordSlotData target_02032274
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define HideTransferPromptControls target_020387d4
#define SizePromptToText target_020388fc
#define GetScenePromptConfig target_0203a2dc
#define DestructOverlay14SceneDeleting target_021dea80
#define UpdateSceneLayerAndCounters target_021deda0
#define CallMember38Virtual08_021dedfc target_021dedfc
#define StartSceneTransition target_021e1528
#define NextMicrogameRandomValue target_01ff8024
#define GetMessageString target_0200c3cc
#define RuntimeU32Div target_020b4174
#define IsRecordSlotUsed target_021e2330
#define PickRandomSceneVariant_021e268c target_021e268c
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


 PlaySoundEffect();
 SetSpriteAnimationIndex();
 ConfigurePromptWindow_020386ec();
 HideTransferPromptControls();
 SizePromptToText();
 GetScenePromptConfig();
 MemFill32();
 DestructOverlay14SceneDeleting();
 UpdateSceneLayerAndCounters();
 CallMember38Virtual08_021dedfc();
 StartSceneTransition();
extern M2C_UNK target_01ffe200;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a2cd4;
extern unsigned char target_021b8e24;
extern s32 NextMicrogameRandomValue();
extern s32 GetMessageString();
extern s32 GetRecordSlotData();
extern s32 RuntimeU32Div();
extern s32 target_021a2c24;
extern s32 target_021b5d24;
extern s32 IsRecordSlotUsed();
extern s32 PickRandomSceneVariant_021e268c();

s32 ClearRecordSlot(s32 arg0, s32 arg1) {
    if ((arg1 < 0) || (arg1 >= 4)) {
        return 0;
    }
    MemFill32(0, GetRecordSlotData((s32) &target_021b5d24, arg1), 0xC00U);
    *(&target_021b8e24 + arg1) = 0;
    return 1;
}
