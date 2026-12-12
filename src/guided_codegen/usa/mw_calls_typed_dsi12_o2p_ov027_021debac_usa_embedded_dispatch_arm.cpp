/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateProfileSoundPreview ov027_021debac_usa_embedded_dispatch
#define PlaySelectedSoundPreview target_021e04c4
#define GetTransferContext_020263a8 target_020263a8
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_GetWord31A4 target_0202645c
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdatePatternPlaybackPosition target_021e0990
#define SetSceneControlsVisibility_021e1280 target_021e1280
#define ResetMusicSceneGlobalsAndInit target_021e145c
#define UpdateRecordPlaybackClock target_021e3468
#define DestroySoundHandle target_02005b70
#define LoadSoundBuffer target_020060e8
#define DestructWidget_02012898 target_02012898
#define ApplyPitchScale target_0203465c
#define ShiftLeft6 target_020346b8
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define _s32_div_f target_020b3f68
#define ConvertDialAngleToTempo target_021e1174
#define GetTouchPosition target_020059b4
#define GetTempoScaledValue target_02034698
#define FX_Atan2Idx target_0208fa18
#define InitSoundHandle target_02005b54
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define ConstructListControl target_02011f90
#define ConstructFadeState target_020346c0
#define ConstructSceneBaseControls target_02035084
#define ConstructResourceHandle target_0200138c
#define FreeHeapLocked target_0200274c
#define PlaySoundEffect target_02005ba4
#define StopSoundAndFreeBuffer target_020061c8
#define SetControlVisibility target_0200ea20
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define InitTempoTiming target_020346e8
#define DestroySceneWidgetResources target_02035ad4
#define ActivateButtonAndPlaySound target_02037bd4
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define ConstructArrayElements target_020b5f70
#define HideBgLayers_021e0fd8 target_021e0fd8
#define UpdateSoundItemEntryAnimation target_021e1030
#define RefreshSelectedItemHighlight target_021e1204
#define RefreshSignedLevelIndicator target_021e1310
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
extern "C" M2C_UNK * GetTransferContext_020263a8(void);
extern "C" M2C_UNK * GetTransferContext_020263b8(void);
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
extern "C" s32 DestroySoundHandle(void *);
extern "C" s32 LoadSoundBuffer(void *, s32);
extern "C" s32 DestructWidget_02012898(void *);
extern "C" s32 Transfer_GetWord31A4(void);
extern "C" s32 ApplyPitchScale(s32, s32);
extern "C" s32 ShiftLeft6(s32, s32);
extern "C" s32 NNS_SndArcPlayerStartSeqArcEx(s32, s32, s32, s32, s32, s32);
extern "C" s32 _s32_div_f(s32, s32);
extern "C" s32 ConvertDialAngleToTempo(s32);
extern "C" u16 * GetTouchPosition(void *);
extern "C" u16 GetTempoScaledValue(s32, s32);
extern "C" u16 FX_Atan2Idx(s32, s32);
extern "C" void * InitSoundHandle(void *);
extern "C" void * ConstructMenuControlBaseB(void *);
extern "C" void * ConstructWidgetList_02011758(void *);
extern "C" void * ConstructListControl(void *);
extern "C" void * ConstructFadeState(void *);
extern "C" void * ConstructSceneBaseControls(void *, void *);
extern "C" void ConstructResourceHandle(void *);
extern "C" void FreeHeapLocked(void);
extern "C" void PlaySoundEffect(void *, s32);
extern "C" void StopSoundAndFreeBuffer(void *);
extern "C" void SetSpriteAnimationIndex(void *, s16);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
extern "C" void SetEntryAnimation(void *, s32, s32);
extern "C" void ShowControlWithParams(void *, s32, s32, s32, u8);
extern "C" void InitTempoTiming(void *, s32);
extern "C" void DestroySceneWidgetResources(void);
extern "C" void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
extern "C" void NNS_SndPlayerSetVolume(void **, s8);
extern "C" void NNS_SndPlayerSetTrackPitch(void **, s32, s32);
extern "C" void SndPlayerSetTrackPan(void **, s32, s8);
extern "C" void NNS_SndPlayerSetTempoRatio(void **, u16);
extern "C" void ConstructArrayElements(void *, s32, s32, void *, void *);
extern "C" void PlaySelectedSoundPreview(void *, void *);
extern "C" void UpdatePatternPlaybackPosition(void *);
extern "C" void HideBgLayers_021e0fd8(void);
extern "C" void UpdateSoundItemEntryAnimation(void *, s32);
extern "C" void RefreshSelectedItemHighlight(void *);
extern "C" void SetSceneControlsVisibility_021e1280(void *);
extern "C" void RefreshSignedLevelIndicator(void *);


struct MethodTable3 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual M2C_UNK invoke(...);
};
extern "C" void UpdateProfileSoundPreview(void *arg0) {
    s32 var_r5;

    if (M2C_FIELD(&target_020c975c, u8 *, 0x78) != 0) {
        var_r5 = M2C_FIELD(&target_020c975c, s32 *, 4);
    } else {
        var_r5 = 0;
    }
    if ((var_r5 & 0x40) || (var_r5 & 0x400)) {
        PlaySelectedSoundPreview(arg0, ((u8 *)arg0) + 0x8D18);
    }
    if ((var_r5 & 0x80) || (var_r5 & 2)) {
        PlaySelectedSoundPreview(arg0, ((u8 *)arg0) + 0x9168);
    }
    if ((var_r5 & 0x10) || (var_r5 & 1)) {
        PlaySelectedSoundPreview(arg0, ((u8 *)arg0) + 0x8FF8);
    }
    if ((var_r5 & 0x20) || (var_r5 & 0x800)) {
        PlaySelectedSoundPreview(arg0, ((u8 *)arg0) + 0x8E88);
    }
    UpdatePatternPlaybackPosition(arg0);
    SetSceneControlsVisibility_021e1280(arg0);
    if (GetTransferContext_020263a8() != NULL) {
        GetTransferContext_020263b8();
        SetSpriteAnimationIndex(((u8 *)arg0) + 0xCFA8, (s16) (0x126 - Transfer_GetWord31A4()));
    }
    ((MethodTable3 *)(((u8 *)(arg0) + 0x38)))->invoke(M2C_FIELD((((u8 *)arg0) + M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, -0xC)), s32 *, 0x1C));
}