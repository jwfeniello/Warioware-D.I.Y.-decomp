/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSoundItemEntryAnimation ov027_021e1030_usa_point_update
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define GetTransferContext_020263a8 target_020263a8
#define GetTransferContext_020263b8 target_020263b8
#define ResetMusicSceneGlobalsAndInit target_021e145c
#define UpdateRecordPlaybackClock target_021e3468
#define ApplyPitchScale target_0203465c_a3
#define _s32_div_f target_020b3f68_a3
#define ConvertDialAngleToTempo target_021e1174_a3
#define DestroySoundHandle target_02005b70
#define LoadSoundBuffer target_020060e8
#define DestructWidget_02012898 target_02012898
#define Transfer_GetWord31A4 target_0202645c
#define ShiftLeft6 target_020346b8
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define FX_Atan2Idx target_0208fa18_a8
#define GetTouchPosition target_020059b4_a2
#define GetTempoScaledValue target_02034698
#define FreeHeapLocked target_0200274c_a1
#define PlaySoundEffect target_02005ba4_a4
#define InitTempoTiming target_020346e8_a3
#define NNS_SndPlayerSetTempoRatio target_0208c3f0_a3
#define HideBgLayers_021e0fd8 target_021e0fd8_a3
#define RefreshSignedLevelIndicator target_021e1310_a2
#define ConstructMenuControlBaseB target_0200feb4_a4
#define InitSoundHandle target_02005b54
#define ConstructWidgetList_02011758 target_02011758
#define ConstructListControl target_02011f90
#define ConstructFadeState target_020346c0
#define ConstructSceneBaseControls target_02035084
#define ConstructResourceHandle target_0200138c
#define StopSoundAndFreeBuffer target_020061c8
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define ShowControlWithParams target_02012198
#define DestroySceneWidgetResources target_02035ad4
#define ActivateButtonAndPlaySound target_02037bd4
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define SndPlayerSetTrackPan target_0208c3d0
#define ConstructArrayElements target_020b5f70
#define PlaySelectedSoundPreview target_021e04c4
#define UpdatePatternPlaybackPosition target_021e0990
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
M2C_UNK * GetTransferContext_020263a8(void);
M2C_UNK * GetTransferContext_020263b8(void);
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c975c;
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e1454;
extern M2C_UNK ResetMusicSceneGlobalsAndInit;
extern M2C_UNK target_021e1464;
extern M2C_UNK target_021e2180;
extern M2C_UNK target_021e236c;
extern M2C_UNK target_021e24fc;
extern M2C_UNK target_021e255c;
extern M2C_UNK target_021e25cc;
extern M2C_UNK UpdateRecordPlaybackClock;
extern s32 target_021e2968;
extern s32 target_021e3368;
extern void *target_021cb850;
s32  ApplyPitchScale(s32, s32, s32);
s32  _s32_div_f(s32, s32, s32);
s32  ConvertDialAngleToTempo(s32, s32, s32);
s32 DestroySoundHandle(void *);
s32 LoadSoundBuffer(void *, s32);
s32 DestructWidget_02012898(void *);
s32 Transfer_GetWord31A4(void);
s32 ShiftLeft6(s32, s32);
s32 NNS_SndArcPlayerStartSeqArcEx(s32, s32, s32, s32, s32, s32);
u16  FX_Atan2Idx(s32, s32, s32, s32, s32, s32, s32, s32);
u16 *  GetTouchPosition(void *, s32);
u16 * target_020059b4(void *);
u16 GetTempoScaledValue(s32, s32);
u16 target_0208fa18(s32, s32);
void  FreeHeapLocked(s32);
void  PlaySoundEffect(void *, s32, s32, s32);
void  target_02011960_a4(void *, s32, s32, s32);
void  InitTempoTiming(void *, s32, s32);
void  NNS_SndPlayerSetTempoRatio(void **, u16, s32);
void  HideBgLayers_021e0fd8(s32, s32, s32);
void  RefreshSignedLevelIndicator(void *, s32);
void *  ConstructMenuControlBaseB(void *, s32, s32, s32);
void * InitSoundHandle(void *);
void * target_0200feb4(void *);
void * ConstructWidgetList_02011758(void *);
void * ConstructListControl(void *);
void * ConstructFadeState(void *);
void * ConstructSceneBaseControls(void *, void *);
void ConstructResourceHandle(void *);
void target_0200274c(void);
void target_02005ba4(void *, s32);
void StopSoundAndFreeBuffer(void *);
void SetSpriteAnimationIndex(void *, s16);
void SetControlVisibility(void *, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void SetEntryAnimation(void *, s32, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void target_020346e8(void *, s32);
void DestroySceneWidgetResources(void);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void NNS_SndPlayerSetVolume(void **, s8);
void NNS_SndPlayerSetTrackPitch(void **, s32, s32);
void SndPlayerSetTrackPan(void **, s32, s8);
void target_0208c3f0(void **, u16);
void ConstructArrayElements(void *, s32, s32, void *, void *);
void PlaySelectedSoundPreview(void *, void *);
void UpdatePatternPlaybackPosition(void *);
void target_021e1030(void *, s32);
void RefreshSelectedItemHighlight(void *);
void SetSceneControlsVisibility_021e1280(void *);

void UpdateSoundItemEntryAnimation(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s16 temp_r4;
    s16 temp_r5;
    s32 temp_r1;

    temp_r5 = VOL_FIELD(&target_021e3368, s16 *, 0xC2);
    temp_r4 = VOL_FIELD(&target_021e3368, s16 *, 0xC4);
    outgoing_0 = 4;
    MoveWidgetToAbsolutePositionAlt(arg0 + 0x2C48, (s16) (temp_r5 - 0x40), (s32) temp_r4, 0x20U, outgoing_0);
    outgoing_0 = 4;
    MoveWidgetToAbsolutePositionAlt(arg0 + 0x2DB8, temp_r5, (s32) temp_r4, 0x20U, outgoing_0);
    SetEntryAnimation(arg0 + 0x2DB8, 0, arg1 * 2);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e2180, s32 *, 0x98);
        point.y = VOL_FIELD(&target_021e2180, s32 *, 0x9C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x2E6C)) = point;
    }
}
