/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundPatternColumnValue ov018_021f4d20_usa_buffer_layout
#define DrawGlyphToImageBuffer target_02039a64
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define _s32_div_f target_020b3f68
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
#define InitSongArrangementScene target_021ed9a0
#define GetCurrentSoundSelectionValue target_021f78e4
#define IsArrangementMode5 target_021f7928
#define IsArrangementMode1 target_021f7940
#define HasActiveSoundPattern target_021f7958
#define IsArrangementModeAtMost2 target_021f79a0
#define IsSoundOptionFlag4Clear target_021f79c0
#define IsSoundOptionFlag5Clear target_021f7a48
#define IsArrangementBarEditable target_021f7a8c
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define GetArrangementBarX target_021f44b0
#define GetMessageString target_0200c3cc
#define ComputeRecordTempoValue target_02031e90
#define GetCurrentSoundSelectionByte target_021f78a0
#define GetTouchPosition target_020059b4
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define CopyTilemapRectangle target_0200906c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationIfChanged target_0200aa6c
#define StartAnimationSimple target_0200d730
#define UpdateAnimationTimer target_0200d814
#define EnableButtonAndRefresh target_0200e47c
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
#define SetControlOffsetYAndRefresh target_0200f67c
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define CopySoundRecord target_02031e70
#define ClearAndInitTrackData target_02031ebc
#define InitTempoTiming target_020346e8
#define ComputeMusicPlaybackPosition target_02034728
#define AnimatePromptTextFromTable target_02037cf8
#define ConfigurePromptWindow_0203812c target_0203812c
#define ConfigurePromptPositions_0203822c target_0203822c
#define ConfigurePromptActions_02038290 target_02038290
#define ConfigurePromptWindow_02038514 target_02038514
#define SetSelectionPromptLayout target_02038880
#define SizePromptToText target_020388fc
#define SetWidgetValueAndAnimate target_02039324
#define AnimatePromptText target_0203956c
#define SetPromptTextImmediate target_02039814
#define ShowElementAtD4C target_02039834
#define HideElementAtD4C target_0203984c
#define HideEditorPanelWithMotion target_02039864
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define MemCopyAsm target_020956d8
#define ResetInstrumentPickerSprites target_021deb10
#define UploadDrumPreviewTiles target_021def24
#define PositionSoundPatternCursor target_021f3460
#define RefreshArrangementBarImages target_021f3560
#define UpdateTempoIndexDigits target_021f3698
#define UpdatePlaybackTimeDigits target_021f374c
#define UpdateSongLengthTimeDigits target_021f38f0
#define UpdateSoundPatternMarker target_021f39e0
#define RefreshArrangementBarControls_021f3af0 target_021f3af0
#define RefreshArrangementStripPositions target_021f3c7c
#define UpdateArrangementPreviewPlayback target_021f3d84
#define PlayChannelPatternPreview_021f41a4 target_021f41a4
#define StartSongRecordPreview target_021f42e8
#define SetBgLayersVisibility_021f4430 target_021f4430
#define SetArrangementStripSpritePosition target_021f4464
#define UpdateSoundPatternHighlights target_021f4510
#define SaveSongUndoSnapshot target_021f4584
#define SaveSongUndoSnapshotNoAnim target_021f4620
#define SaveSongUndoSnapshotFromSource target_021f46b4
#define RestoreSoundEditorSnapshot target_021f4778
#define RefreshSoundPatternView_021f4af8 target_021f4af8
#define SetSoundSlotParameter target_021f4ca0
#define SetSoundSlotSelection target_021f4ce0
#define UpdateScrollingArrangementScore target_021f4e44
#define UpdateScrollingScoreNotes target_021f574c
#define DoNothing_021f5ba0 target_021f5ba0
#define InitScorePlaybackView target_021f5fec
#define SelectSoundPattern target_021f6550
#define SetSoundEditorMode target_021f66a4
#define SelectArrangementSlot target_021f6df4
#define BuildSoundPatternBeatMasks target_021f6f18
#define UpdateTrackPlayMarker target_021f706c
#define CopySoundPattern target_021f719c
#define MoveSongRecord target_021f7238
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
extern int DrawGlyphToImageBuffer();
extern int NNS_SndArcPlayerStartSeqArcEx();
extern int _s32_div_f();
extern int IsSoundPatternInactive_021ed3c8();
extern int InitSongArrangementScene();
extern int GetCurrentSoundSelectionValue();
extern int IsArrangementMode5();
extern int IsArrangementMode1();
extern int HasActiveSoundPattern();
extern int IsArrangementModeAtMost2();
extern int IsSoundOptionFlag4Clear();
extern int IsSoundOptionFlag5Clear();
extern int IsArrangementBarEditable();
extern short GetAbsoluteX();
extern short GetAbsoluteY();
extern short GetArrangementBarX();
extern signed char * GetMessageString();
extern u8 target_020c94f4[];
extern u8 target_020c97d8[];
extern u8 target_0219f010[];
extern u8 target_021a0b5c[];
extern u8 target_021a2760[];
extern u8 target_021a2b6b[];
extern u8 target_021a2b75[];
extern u8 target_021a2be4[];
extern u8 target_021a2bf4[];
extern u8 target_021a2bf8[];
extern u8 target_021a2bfc[];
extern u8 target_021a2c08[];
extern u8 target_021a2c0c[];
extern u8 target_021a2c1c[];
extern u8 target_021a2c20[];
extern u8 target_021a2c24[];
extern u8 target_021a2c9c[];
extern u8 target_021a5d24[];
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
extern u8 target_0220b5dc[];
extern u8 target_0220b5e0[];
extern unsigned char ComputeRecordTempoValue();
extern unsigned char GetCurrentSoundSelectionByte();
extern unsigned short * GetTouchPosition();
extern void PlaySoundEffect();
extern void PlaySoundEffectAlt();
extern void CopyTilemapRectangle();
extern void SetSpriteAnimationIndex();
extern void SetAnimationIfChanged();
extern void StartAnimationSimple();
extern void UpdateAnimationTimer();
extern void EnableButtonAndRefresh();
extern void SetWidgetPosition();
extern void SetControlVisibility();
extern void SetAnimationActive();
extern void SetControlPositionAndRefresh();
extern void MoveWidgetToAbsolutePositionAlt();
extern void RestartControlAnimation();
extern void SetControlOffsetYAndRefresh();
extern void SetEntryAnimation();
extern void ShowControlWithParams();
extern void CopySoundRecord();
extern void ClearAndInitTrackData();
extern void InitTempoTiming();
extern void ComputeMusicPlaybackPosition();
extern void AnimatePromptTextFromTable();
extern void ConfigurePromptWindow_0203812c();
extern void ConfigurePromptPositions_0203822c();
extern void ConfigurePromptActions_02038290();
extern void ConfigurePromptWindow_02038514();
extern void SetSelectionPromptLayout();
extern void SizePromptToText();
extern void SetWidgetValueAndAnimate();
extern void AnimatePromptText();
extern void SetPromptTextImmediate();
extern void ShowElementAtD4C();
extern void HideElementAtD4C();
extern void HideEditorPanelWithMotion();
extern void NNS_SndPlayerSetVolume();
extern void SndPlayerSetTrackPan();
extern void NNS_SndPlayerSetTempoRatio();
extern void MemCopyAsm();
extern void ResetInstrumentPickerSprites();
extern void UploadDrumPreviewTiles();
extern void PositionSoundPatternCursor();
extern void RefreshArrangementBarImages();
extern void UpdateTempoIndexDigits();
extern void UpdatePlaybackTimeDigits();
extern void UpdateSongLengthTimeDigits();
extern void UpdateSoundPatternMarker();
extern void RefreshArrangementBarControls_021f3af0();
extern void RefreshArrangementStripPositions();
extern void UpdateArrangementPreviewPlayback();
extern void PlayChannelPatternPreview_021f41a4();
extern void StartSongRecordPreview();
extern void SetBgLayersVisibility_021f4430();
extern void SetArrangementStripSpritePosition();
extern void UpdateSoundPatternHighlights();
extern void SaveSongUndoSnapshot();
extern void SaveSongUndoSnapshotNoAnim();
extern void SaveSongUndoSnapshotFromSource();
extern void RestoreSoundEditorSnapshot();
extern void RefreshSoundPatternView_021f4af8();
extern void SetSoundSlotParameter();
extern void SetSoundSlotSelection();
extern void target_021f4d20();
extern void UpdateScrollingArrangementScore();
extern void target_021f5298();
extern void UpdateScrollingScoreNotes();
extern void DoNothing_021f5ba0();
extern void InitScorePlaybackView();
extern void SelectSoundPattern();
extern void SetSoundEditorMode();
extern void SelectArrangementSlot();
extern void BuildSoundPatternBeatMasks();
extern void UpdateTrackPlayMarker();
extern void CopySoundPattern();
extern void MoveSongRecord();
extern void ComputeTempoScaledTime();
extern void SelectSoundPanelLayout();

void  SetSoundPatternColumnValue(void *a1, unsigned char a2, unsigned char a3)
{
  int i; 

  for ( i = 0; i < *(unsigned char *)((*(u32 *)target_021a2c1c) + 6); ++i )
    *(u8 *)(a2 + (276 * i + ((*(u32 *)target_021a2c1c) + 273))) = a3;
}
