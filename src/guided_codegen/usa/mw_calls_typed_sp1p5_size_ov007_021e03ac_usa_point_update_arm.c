/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartFadeAndSetCursor_021e03ac ov007_021e03ac_usa_point_update
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define HandleCreationNameEntryPrompt target_021e545c
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define ConstructResourceHandle target_0200138c
#define FreeHeapLocked target_0200274c
#define OperatorDelete_02002878 target_02002878
#define GetTouchPosition target_020059b4
#define InitSoundHandle target_02005b54
#define DestroySoundHandle target_02005b70
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define ConstructSceneControlBase target_02008c18
#define DestructImageBufferC target_02008c44
#define ReleaseTileBuffer target_02008dec
#define SetSpriteAnimationIndex target_0200aa2c
#define DestroyMemberAt20 target_0200cd04
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define SetEntryAnimation target_02011960
#define ConstructListControl target_02011f90
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define ConstructFadeState target_020346c0
#define InitTempoTiming target_020346e8
#define ConstructSceneBaseControls target_02035084
#define DestructSceneControlBaseMembers target_0203553c
#define DestroySceneWidgetResources target_02035ad4
#define _s32_div_f target_020b3f68
#define ConstructArrayElements target_020b5f70
#define DestroyArray target_020b6020
#define ShutdownSceneResources_021e009c target_021e009c
#define HandleRecordLabelTouch target_021e0e78
#define CopyWordPair_021e16f4 target_021e16f4
#define HideBgLayers_021e2bb4 target_021e2bb4
#define OpenSelectedRecordSlot target_021e2be8
#define DrawRecordCardLabels target_021e30b0
#define UpdateSceneControls_021e3714 target_021e3714
#define RefreshSelectedRecordTempo target_021e38dc
#define BuildRecordPlayOrder target_021e3be4
#define ScrollSelectedRecordIntoView target_021e3f40
#define ComputePlaybackTempoStep target_021e40bc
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
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_021a2b3c;
extern M2C_UNK target_021e5260;
extern M2C_UNK HandleCreationNameEntryPrompt;
extern M2C_UNK target_021e55d4;
extern M2C_UNK target_021e5634;
extern M2C_UNK target_021e56a4;
extern s32 ConstructImageBuffer();
extern s32 DestructImageBuffer();
extern s32 ConstructResourceHandle();
extern s32 FreeHeapLocked();
extern s32 OperatorDelete_02002878();
extern s32 GetTouchPosition();
extern s32 InitSoundHandle();
extern s32 DestroySoundHandle();
extern s32 PlaySoundEffect();
extern s32 PlaySoundEffectAlt();
extern s32 ConstructSceneControlBase();
extern s32 DestructImageBufferC();
extern s32 ReleaseTileBuffer();
extern s32 SetSpriteAnimationIndex();
extern s32 DestroyMemberAt20();
extern s32 SetControlVisibility();
extern s32 SetControlPositionAndRefresh();
extern s32 ConstructMenuControlBaseB();
extern s32 ConstructWidgetList_02011758();
extern s32 SetEntryAnimation();
extern s32 ConstructListControl();
extern s32 ShowControlWithParams();
extern s32 DestructWidget_02012898();
extern s32 DestructWidgetList_02012908();
extern s32 ConstructFadeState();
extern s32 InitTempoTiming();
extern s32 ConstructSceneBaseControls();
extern s32 DestructSceneControlBaseMembers();
extern s32 DestroySceneWidgetResources();
extern s32 ActivateButtonAndPlaySound();
extern s32 _s32_div_f();
extern s32 ConstructArrayElements();
extern s32 DestroyArray();
extern s32 ShutdownSceneResources_021e009c();
extern s32 HandleRecordLabelTouch();
extern s32 CopyWordPair_021e16f4();
extern s32 HideBgLayers_021e2bb4();
extern s32 OpenSelectedRecordSlot();
extern s32 DrawRecordCardLabels();
extern s32 UpdateSceneControls_021e3714();
extern s32 RefreshSelectedRecordTempo();
extern s32 BuildRecordPlayOrder();
extern s32 ScrollSelectedRecordIntoView();
extern s32 ComputePlaybackTempoStep();

void StartFadeAndSetCursor_021e03ac(void *arg0, void *arg1) {
    s32 outgoing_0;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, arg1, 0U, 1, outgoing_0);
    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0xF24C), 2, 0x10, 1, (s8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e5260, s32 *, 0x110);
        point.y = VOL_FIELD(&target_021e5260, s32 *, 0x114) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xF300)) = point;
    }
}
