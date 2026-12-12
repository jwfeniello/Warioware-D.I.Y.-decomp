/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConvertDialAngleToTempo ov027_021e1174_usa_global_field
#define _s32_div_f target_020b3f68
#define DestructWidgetList_02012908 target_02012908
#define DestroySoundHandle target_02005b70
#define LoadSoundBuffer target_020060e8
#define DestroyMemberAt20 target_0200cd04
#define ApplyPitchScale target_0203465c
#define ShiftLeft6 target_020346b8
#define IsIdle target_0208dea0
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define ConstructSoundEditorScene_021e039c target_021e039c
#define GetTouchPosition target_020059b4
#define GetTempoScaledValue target_02034698
#define FX_Atan2Idx target_0208fa18
#define ConstructSceneBaseControls target_02035084
#define DestructSceneControlBaseMembers target_0203553c
#define SceneDestructor_021de7ac target_021de7ac
#define DeletingSceneDestructor_021de98c target_021de98c
#define ConstructResourceHandle target_0200138c
#define FreeHeapLocked target_0200274c
#define OperatorDelete_02002878 target_02002878
#define PlaySoundEffect target_02005ba4
#define StopSoundAndFreeBuffer target_020061c8
#define SetWidgetSpritePriority target_0200a90c
#define UpdateAnimationTimer target_0200d814
#define SetControlVisibility target_0200ea20
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define InitTempoTiming target_020346e8
#define CallInitializeScenePromptControls target_0203566c
#define DestroySceneWidgetResources target_02035ad4
#define ActivateButtonAndPlaySound target_02037bd4
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define NNS_SndHeapLoadState target_0208dd2c
#define DestroyArray target_020b6020
#define StartSceneMusic target_021deb74
#define UpdateProfileSoundPreview target_021debac
#define CallMember38Virtual08_021decb4 target_021decb4
#define DestroySceneBuffers target_021df880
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

#define LOBYTE(v) (((u8 *)&(v))[0])
#define HIBYTE(v) (((u8 *)&(v))[1])
#define LOWORD(v) (((u16 *)&(v))[0])
#define HIWORD(v) (((u16 *)&(v))[1])
#define LODWORD(v) (((u32 *)&(v))[0])
#define HIDWORD(v) (((u32 *)&(v))[1])
#define SBYTE1(v) (((s8 *)&(v))[1])
#define SBYTE2(v) (((s8 *)&(v))[2])
#define BYTE1(v) (((u8 *)&(v))[1])
#define BYTE2(v) (((u8 *)&(v))[2])
#define BYTE3(v) (((u8 *)&(v))[3])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int ** DestructWidgetList_02012908();
extern int DestroySoundHandle();
extern int LoadSoundBuffer();
extern int DestroyMemberAt20();
extern int ApplyPitchScale();
extern int ShiftLeft6();
extern int IsIdle();
extern int NNS_SndArcPlayerStartSeqArcEx();
extern int _s32_div_f();
extern int target_021de508();
extern int target_021de824();
extern int target_021e023c();
extern int ConstructSoundEditorScene_021e039c();
extern int target_021e1174();
extern unsigned short * GetTouchPosition();
extern unsigned short GetTempoScaledValue();
extern unsigned short FX_Atan2Idx();
extern void * ConstructSceneBaseControls();
extern void * DestructSceneControlBaseMembers();
extern void * SceneDestructor_021de7ac();
extern void * DeletingSceneDestructor_021de98c();
extern void ConstructResourceHandle();
extern void FreeHeapLocked();
extern void OperatorDelete_02002878();
extern void PlaySoundEffect();
extern void StopSoundAndFreeBuffer();
extern void SetWidgetSpritePriority();
extern void UpdateAnimationTimer();
extern void SetControlVisibility();
extern void MoveWidgetToAbsolutePositionAlt();
extern void SetEntryAnimation();
extern void ShowControlWithParams();
extern void InitTempoTiming();
extern void CallInitializeScenePromptControls();
extern void DestroySceneWidgetResources();
extern void ActivateButtonAndPlaySound();
extern void NNS_SndPlayerSetVolume();
extern void NNS_SndPlayerSetTrackPitch();
extern void SndPlayerSetTrackPan();
extern void NNS_SndPlayerSetTempoRatio();
extern void NNS_SndHeapLoadState();
extern void DestroyArray();
extern void StartSceneMusic();
extern void UpdateProfileSoundPreview();
extern void CallMember38Virtual08_021decb4();
extern void target_021dece0();
extern void DestroySceneBuffers();
extern void HideBgLayers_021e0fd8();
extern void UpdateSoundItemEntryAnimation();
extern void RefreshSelectedItemHighlight();
extern void RefreshSignedLevelIndicator();


struct SharedState {
    unsigned char padding[0xB2C];
    unsigned char *entry;
};
extern struct SharedState target_021cad24;

int ConvertDialAngleToTempo(int a1, int a2)
{
  return 120 * _s32_div_f(30720 * a2 / 2048, 10 * target_021cad24.entry[0x101] + 60);
}
