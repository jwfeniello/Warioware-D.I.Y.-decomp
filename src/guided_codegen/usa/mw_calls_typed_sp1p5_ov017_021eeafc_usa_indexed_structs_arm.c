/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateZoomIndicatorScale ov017_021eeafc_usa_indexed_structs
#define LinearInterpolate target_0200c4b8
#define SetWidgetSpritePriority target_0200a90c
#define SetControlVisibility target_0200ea20
#define InitLidCallbacks target_02026910
#define InitGameSystems target_02027f3c
#define RunWithHandlerAndGetResult target_0209b9ac
#define WaitRtcCommand_c5c0 target_0209c634
#define memcmp target_020a8d1c
#define FormatDecimalWidth target_0224a764
#define AdvanceKeyframes target_0200cdc4
#define _s32_div_f target_020b3f68
#define SeedMicrogameRandomState target_01ff813c
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define InitCartridgeDevice target_02006cb0
#define SetAnimationActive target_0200ee2c
#define MemCopyWrapper target_0201856c
#define RequestChannelClose_0201dd94 target_0201dd94
#define RequestChannelTransition target_0201def8
#define MemClearWrapper target_02020b8c
#define DrawTextEditorObjectLabel target_0203c1b8
#define UpdateTextEditorModeSprites target_0203c72c
#define SetSelectedEntrySprite target_0203c8e4
#define SetTextEditorCursorOrigin target_0203c940
#define RefreshTextEditorLines target_0203c970
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
#define NNSi_G2dTextCanvasDrawTaggedText target_0208b9cc
#define MTX_ScaleApply22 target_0208f680
#define MemFill32_0209561c target_0209561c
#define MemCopyAsm target_020956d8
#define MemClear target_020b68d0
#define UpdateObjectCapacityAnimation target_021e94fc
#define UpdateSlotCountDigits target_021e95a0
#define ShowTransferChoiceWidgets_021fd478 target_021fd478
#define ResetTransferPromptState target_021ff934
#define SaveNetworkProfile target_0223cadc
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
extern int LinearInterpolate();
extern int InitLidCallbacks();
extern int InitGameSystems();
extern int target_0207c324();
extern int RunWithHandlerAndGetResult();
extern int WaitRtcCommand_c5c0();
extern int memcmp();
extern int target_02248fcc();
extern int FormatDecimalWidth();
extern u8 target_021cdb44[];
extern u8 target_0225624c[];
extern u8 target_02256254[];
extern unsigned int AdvanceKeyframes();
extern unsigned long long _s32_div_f();
extern void SeedMicrogameRandomState();
extern void PlaySoundEffect();
extern void PlaySoundEffectAlt();
extern void InitCartridgeDevice();
extern void SetWidgetSpritePriority();
extern void SetControlVisibility();
extern void SetAnimationActive();
extern void MemCopyWrapper();
extern void RequestChannelClose_0201dd94();
extern void RequestChannelTransition();
extern void MemClearWrapper();
extern void DrawTextEditorObjectLabel();
extern void UpdateTextEditorModeSprites();
extern void target_0203c7e0();
extern void SetSelectedEntrySprite();
extern void SetTextEditorCursorOrigin();
extern void RefreshTextEditorLines();
extern void target_0207fdb0();
extern void NNSi_G2dTextCanvasDrawText();
extern void NNSi_G2dTextCanvasDrawTaggedText();
extern void MTX_ScaleApply22();
extern void target_02093548();
extern void MemFill32_0209561c();
extern void MemCopyAsm();
extern void MemClear();
extern void target_021e896c();
extern void UpdateObjectCapacityAnimation();
extern void UpdateSlotCountDigits();
extern void ShowTransferChoiceWidgets_021fd478();
extern void ResetTransferPromptState();
extern void target_02214378();
extern void SaveNetworkProfile();
extern void target_022470a0();
extern void target_02247498();
extern void target_0224a720();

void  UpdateZoomIndicatorScale(void *a1)
{
  int v2; 
  int v3; 

  v2 = *((int *)a1 + 20247) >> 12;
  SetControlVisibility((char *)a1 + 80976, v2 - 12 >= 0);
  if ( v2 - 12 >= 0 )
  {
    v3 = LinearInterpolate(v2 - 12, 0, 8, 0x2000, 4096);
    if ( v2 - 12 >= 8 )
      v3 = 4096;
    u32 *scale=(u32 *)((char *)a1+81176);
    scale[3] = v3;
    scale[4] = v3;
    SetWidgetSpritePriority(scale);
  }
}
