/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartFadeAndSetCursor_021e0928 ov027_021e0928_usa_point_update
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define ResetMusicSceneGlobalsAndInit target_021e145c
#define ConstructResourceHandle target_0200138c
#define FreeHeapLocked target_0200274c
#define GetTouchPosition target_020059b4
#define InitSoundHandle target_02005b54
#define DestroySoundHandle target_02005b70
#define PlaySoundEffect target_02005ba4
#define LoadSoundBuffer target_020060e8
#define StopSoundAndFreeBuffer target_020061c8
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define MoveWidgetToAbsolutePosition target_0200efac
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define SetEntryAnimation target_02011960
#define ConstructListControl target_02011f90
#define DestructWidget_02012898 target_02012898
#define GetTransferContext_020263a8 target_020263a8
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_GetWord31A4 target_0202645c
#define GetTempoScaledValue target_02034698
#define ShiftLeft6 target_020346b8
#define ConstructFadeState target_020346c0
#define InitTempoTiming target_020346e8
#define ConstructSceneBaseControls target_02035084
#define DestroySceneWidgetResources target_02035ad4
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define _s32_div_f target_020b3f68
#define ConstructArrayElements target_020b5f70
#define PlaySelectedSoundPreview target_021e04c4
#define UpdatePatternPlaybackPosition target_021e0990
#define HideBgLayers_021e0fd8 target_021e0fd8
#define UpdateSoundItemEntryAnimation target_021e1030
#define RefreshSelectedItemHighlight target_021e1204
#define SetSceneControlsVisibility_021e1280 target_021e1280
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
extern M2C_UNK target_020c975c;
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e1454;
extern M2C_UNK ResetMusicSceneGlobalsAndInit;
extern M2C_UNK target_021e2180;
extern M2C_UNK target_021e236c;
extern M2C_UNK target_021e24fc;
extern M2C_UNK target_021e255c;
extern M2C_UNK target_021e25cc;
extern s32 ConstructResourceHandle();
extern s32 FreeHeapLocked();
extern s32 GetTouchPosition();
extern s32 InitSoundHandle();
extern s32 DestroySoundHandle();
extern s32 PlaySoundEffect();
extern s32 LoadSoundBuffer();
extern s32 StopSoundAndFreeBuffer();
extern s32 SetSpriteAnimationIndex();
extern s32 SetControlVisibility();
extern s32 MoveWidgetToAbsolutePosition();
extern s32 ConstructMenuControlBaseB();
extern s32 ConstructWidgetList_02011758();
extern s32 SetEntryAnimation();
extern s32 ConstructListControl();
extern s32 ShowControlWithParams();
extern s32 DestructWidget_02012898();
extern s32 GetTransferContext_020263a8();
extern s32 GetTransferContext_020263b8();
extern s32 Transfer_GetWord31A4();
extern s32 GetTempoScaledValue();
extern s32 ShiftLeft6();
extern s32 ConstructFadeState();
extern s32 InitTempoTiming();
extern s32 ConstructSceneBaseControls();
extern s32 DestroySceneWidgetResources();
extern s32 ActivateButtonAndPlaySound();
extern s32 NNS_SndPlayerSetVolume();
extern s32 NNS_SndPlayerSetTrackPitch();
extern s32 SndPlayerSetTrackPan();
extern s32 NNS_SndPlayerSetTempoRatio();
extern s32 NNS_SndArcPlayerStartSeqArcEx();
extern s32 _s32_div_f();
extern s32 ConstructArrayElements();
extern s32 PlaySelectedSoundPreview();
extern s32 UpdatePatternPlaybackPosition();
extern s32 HideBgLayers_021e0fd8();
extern s32 UpdateSoundItemEntryAnimation();
extern s32 RefreshSelectedItemHighlight();
extern s32 SetSceneControlsVisibility_021e1280();
extern u32 target_020ca010;
extern void *target_021cb850;

void StartFadeAndSetCursor_021e0928(void *arg0, void *arg1) {
    s32 outgoing_0;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, arg1, 0U, 1, outgoing_0);
    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0xD050), 2, 0x10, 1, (s8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e2180, s32 *, 0xA0);
        point.y = VOL_FIELD(&target_021e2180, s32 *, 0xA4) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xD104)) = point;
    }
}
