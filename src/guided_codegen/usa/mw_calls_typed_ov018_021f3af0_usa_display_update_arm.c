/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshArrangementBarControls_021f3af0 ov018_021f3af0_usa_display_update
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
#define IsSoundOptionFlag4Clear target_021f79c0
#define IsArrangementBarEditable target_021f7a8c
#define DestructWidgetList_02012908 target_02012908
#define DestructSceneControlBaseMembers target_0203553c
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define ShowControlWithParams target_02012198
#define DestructWidget_02012898 target_02012898
#define ComputeRecordTempoValue target_02031e90
#define InitTempoTiming target_020346e8
#define SetPromptTextImmediate target_02039814
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define DestructInstrumentPickerPanel target_021e0a34
#define SetBgLayersVisibility_021f4430 target_021f4430
#define SetArrangementStripSpritePosition target_021f4464
#define GetArrangementBarX target_021f44b0
#define RestoreSoundEditorSnapshot target_021f4778
#define GetCurrentSoundSelectionValue target_021f78e4
#define IsArrangementMode5 target_021f7928
#define IsArrangementMode1 target_021f7940
#define IsArrangementModeAtMost2 target_021f79a0
#define DestructImageBuffer target_01ff81fc
#define DestructImageBufferC target_02008c44
#define DestructTextPanel target_02046c20
#define DrawGlyphToImageBuffer target_02039a64
#define HasActiveSoundPattern target_021f7958
#define _s32_div_f target_020b3f68
#define GetMessageString target_0200c3cc
#define GetCurrentSoundSelectionByte target_021f78a0
#define DestroySceneObject target_02045da8
#define OperatorDelete_02002878 target_02002878
#define PlaySoundEffect target_02005ba4
#define CopyTilemapRectangle target_0200906c
#define SetSpriteAnimationIndex target_0200aa2c
#define StartAnimationSimple target_0200d730
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ComputeMusicPlaybackPosition target_02034728
#define HideElementAtD4C target_0203984c
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define MemCopyAsm target_020956d8
#define DestroyArray target_020b6020
#define ReleaseSongArrangementResources target_021eeb3c
#define RefreshArrangementBarImages target_021f3560
#define UpdateTempoIndexDigits target_021f3698
#define UpdatePlaybackTimeDigits target_021f374c
#define UpdateSongLengthTimeDigits target_021f38f0
#define UpdateSoundPatternMarker target_021f39e0
#define RefreshArrangementStripPositions target_021f3c7c
#define PlayChannelPatternPreview_021f41a4 target_021f41a4
#define StartSongRecordPreview target_021f42e8
#define UpdateSoundPatternHighlights target_021f4510
#define SaveSongUndoSnapshotNoAnim target_021f4620
#define SaveSongUndoSnapshotFromSource target_021f46b4
#define RefreshSoundPatternView_021f4af8 target_021f4af8
#define DoNothing_021f5ba0 target_021f5ba0
#define SelectSoundPattern target_021f6550
#define SelectArrangementSlot target_021f6df4
#define BuildSoundPatternBeatMasks target_021f6f18
#define UpdateTrackPlayMarker target_021f706c
#define CopySoundPattern target_021f719c
#define ComputeTempoScaledTime target_021f7588
#define SelectSoundPanelLayout target_021f75bc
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

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern s32 * DestructWidgetList_02012908();
extern s32 * DestructSceneControlBaseMembers();
extern s32 DestroySoundHandle();
extern s32 DestroyMemberAt20();
extern s32 ShowControlWithParams();
extern s32 DestructWidget_02012898();
extern s32 ComputeRecordTempoValue();
extern s32 InitTempoTiming();
extern s32 SetPromptTextImmediate();
extern s32 NNS_SndArcPlayerStartSeqArcEx();
extern s32 DestructInstrumentPickerPanel();
extern s32 IsSoundPatternInactive_021ed3c8();
extern s32 SetBgLayersVisibility_021f4430();
extern s32 SetArrangementStripSpritePosition();
extern s32 GetArrangementBarX();
extern s32 RestoreSoundEditorSnapshot();
extern s32 GetCurrentSoundSelectionValue();
extern s32 IsArrangementMode5();
extern s32 IsArrangementMode1();
extern s32 IsArrangementModeAtMost2();
extern s32 IsSoundOptionFlag4Clear(int);
extern s32 IsArrangementBarEditable();
extern u32 * DestructImageBuffer();
extern u32 * DestructImageBufferC();
extern u32 * DestructTextPanel();
extern u32 DrawGlyphToImageBuffer();
extern u32 HasActiveSoundPattern();
extern u64 _s32_div_f();
extern u8 * GetMessageString();
extern u8 target_020c94f4[];
extern u8 target_0219f010[];
extern u8 target_021a0b5c[];
extern u8 target_021a2760[];
extern u8 target_021a2b75[];
extern u8 target_021a2bf4[];
extern u8 target_021a2bfc[];
extern u8 target_021a2c0c[];
extern u8 target_021a2c1c[];
extern u8 target_021a2c24[];
extern u8 GetCurrentSoundSelectionByte();
extern u8 target_021fef78[];
extern u8 target_021fef80[];
extern u8 target_021fef88[];
extern u8 target_021fef92[];
extern u8 target_021fef9c[];
extern u8 target_021fefb0[];
extern u8 target_021fefbc[];
extern u8 target_021fefcc[];
extern u8 target_021fefdc[];
extern u8 target_0220a244[];
extern u8 target_0220ad1c[];
extern u8 target_0220aea0[];
extern u8 target_0220b0a0[];
extern u8 target_0220b29c[];
extern u8 target_0220b39c[];
extern u8 target_0220b5de[];
extern u8 target_0220b5e0[];
extern void ** DestroySceneObject();
extern void OperatorDelete_02002878();
extern void PlaySoundEffect();
extern void CopyTilemapRectangle();
extern void SetSpriteAnimationIndex();
extern void StartAnimationSimple();
extern void UpdateAnimationTimer();
extern void SetWidgetPosition();
extern void SetControlVisibility();
extern void MoveWidgetToAbsolutePositionAlt();
extern void SetEntryAnimation();
extern void ComputeMusicPlaybackPosition();
extern void HideElementAtD4C();
extern void NNS_SndPlayerSetVolume();
extern void SndPlayerSetTrackPan();
extern void NNS_SndPlayerSetTempoRatio();
extern void MemCopyAsm();
extern void DestroyArray();
extern void ReleaseSongArrangementResources();
extern void RefreshArrangementBarImages();
extern void UpdateTempoIndexDigits();
extern void UpdatePlaybackTimeDigits();
extern void UpdateSongLengthTimeDigits();
extern void UpdateSoundPatternMarker();
extern void target_021f3af0();
extern void RefreshArrangementStripPositions();
extern void PlayChannelPatternPreview_021f41a4();
extern void StartSongRecordPreview();
extern void UpdateSoundPatternHighlights();
extern void SaveSongUndoSnapshotNoAnim();
extern void SaveSongUndoSnapshotFromSource();
extern void RefreshSoundPatternView_021f4af8();
extern void DoNothing_021f5ba0();
extern void SelectSoundPattern();
extern void SelectArrangementSlot();
extern void BuildSoundPatternBeatMasks();
extern void UpdateTrackPlayMarker();
extern void CopySoundPattern();
extern void ComputeTempoScaledTime();
extern void SelectSoundPanelLayout();

void RefreshArrangementBarControls_021f3af0(int param_1)

{
  bool bVar1;
  int iVar2;
  
  if ((*(s32 *)target_021a2c24) == 1) {
    bVar1 = IsSoundPatternInactive_021ed3c8((*(s32 *)target_021a2c1c),(*(s32 *)target_021a2bfc));
    if (bVar1) {
      SetControlVisibility(param_1 + 0xb844,1);
    }
    else {
      SetControlVisibility(param_1 + 0xb844,0);
    }
    *(byte *)(param_1 + 0xb134) = *(byte *)(param_1 + 0xb134) | 0x80;
    SetEntryAnimation((void *)(param_1 + 0xb6d4),0,2);
    SetControlVisibility(param_1 + 0xb91c,0);
    SetControlVisibility(param_1 + 0xba8c,0);
    if((*(s32 *)target_021a2c24)!=1)iVar2=0;else iVar2=2;
    SetEntryAnimation((void *)(param_1 + 0xbbfc),0,iVar2);
    SetControlVisibility(param_1 + 0xbe44,0);
    SetControlVisibility(param_1 + 0xbfb4,0);
    return;
  }
  iVar2 = IsSoundOptionFlag4Clear(param_1);
  if (iVar2 == 0) {
    SetEntryAnimation((void *)(param_1 + 0xb6d4),0,2);
  }
  iVar2 = IsArrangementBarEditable(param_1,(*(s32 *)target_021a2bfc));
  if (iVar2 == 0) {
    SetControlVisibility(param_1 + 0xb91c,0);
    SetControlVisibility(param_1 + 0xba8c,0);
    SetEntryAnimation((void *)(param_1 + 0xbbfc),0,2);
    SetControlVisibility(param_1 + 0xbe44,0);
    SetControlVisibility(param_1 + 0xbfb4,0);
    return;
  }
  SetEntryAnimation((void *)(param_1 + 0xbbfc),0,0);
  return;
}
