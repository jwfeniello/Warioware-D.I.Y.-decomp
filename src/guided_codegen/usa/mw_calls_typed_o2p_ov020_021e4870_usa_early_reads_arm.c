/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadSceneScrollInput ov020_021e4870_usa_early_reads
#define GetInputStateByte810 target_020059d8
#define NextMicrogameRandomValue target_01ff8024
#define IsMicrogameTimeUp target_01ffd2b8
#define IsSequenceBeatMinus13 target_01ffdd64
#define IsSequenceBeatMinus9 target_01ffddbc
#define IsSequenceBeatMinus5 target_01ffde14
#define GetSpriteShapeSizeIndex target_02007eb0
#define LinearInterpolate target_0200c4b8
#define OS_CreateThread target_02093140
#define WakeThreadIfNotDone target_020933e0
#define OS_IsThreadTerminated target_02093410
#define WakeThreadLocked target_020934dc
#define HasCurrentRoundEntryValue target_021e1980
#define GetSceneRoundValue target_021e4c80
#define _s32_div_f target_020b3f68
#define RuntimeU32Div target_020b4174
#define GetMenuEntryStatus target_0202a48c
#define CallWithStoredByte_021e7a94 target_021e7a94
#define CopyTilesWithDefault target_01ff87cc
#define CopyBufferRange target_01ff87e8
#define CallChildVirtual24 target_01ffae74
#define UpdateMicrogameInputAndSimulation target_01ffae8c
#define ApplySpriteIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define ReloadSlotSound target_02006014
#define LoadPaletteResourceAt target_02007a24
#define SetupSpriteWithResource target_02007a40
#define LoadObjPaletteSlot target_020086c4
#define SetSceneLayerParams target_02008ddc
#define FillTilemapRange target_02008e20
#define LoadTileResourceAt target_02008fac
#define SetupBgWithResource target_02008fc8
#define SetWidgetSpritePriority target_0200a90c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define SetWidgetListVisibility target_020116a4
#define SetSpriteAnimParams target_020118bc
#define SetMenuEntryStatus target_0202a478
#define SetDailyRecordEntry target_0202a688
#define ProcessField116C target_020343f4
#define LoadSceneGraphicsData target_02034408
#define CopySceneWidgetState target_0203d4b8
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define ReleaseHandleAlt target_0208c2dc
#define SetSceneTimerFields target_021e089c
#define StartSceneRound target_021e3cc0
#define ResetConditionalScenePosition target_021e4034
#define SetSceneTrackPitch target_021e41c4
#define LoadRoundSceneData target_021e490c
#define ResetRecordBuffer_021e4e04 target_021e4e04
#define SelectNextRoundEntry target_021e4e28
#define ShuffleIndexArray target_021e5384
#define LoadIntroductoryRoundEntry target_021e53e0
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
extern s32 NextMicrogameRandomValue();
extern s32 IsMicrogameTimeUp();
extern s32 IsSequenceBeatMinus13();
extern s32 IsSequenceBeatMinus9();
extern s32 IsSequenceBeatMinus5();
extern s32 GetSpriteShapeSizeIndex();
extern s32 LinearInterpolate();
extern s32 OS_CreateThread();
extern s32 WakeThreadIfNotDone();
extern s32 OS_IsThreadTerminated();
extern s32 WakeThreadLocked();
extern s32 HasCurrentRoundEntryValue();
extern s32 GetSceneRoundValue();
extern u64 _s32_div_f();
extern u64 RuntimeU32Div();
extern u8 target_01ffe200[];
extern u8 GetInputStateByte810();
extern u8 GetMenuEntryStatus();
extern u8 target_020c0b70[];
extern u8 target_020c94f4[];
extern u8 target_020c975c[];
extern u8 target_020c97d8[];
extern u8 target_020ca010[];
extern u8 target_021a0a6c[];
extern u8 target_021a0a78[];
extern u8 target_021a0a84[];
extern u8 target_021a0a90[];
extern u8 target_021a0ad0[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b48[];
extern u8 target_021a0b5c[];
extern u8 target_021a2b3c[];
extern u8 target_021a2c38[];
extern u8 target_021a2c44[];
extern u8 target_021a2c54[];
extern u8 target_021a2c78[];
extern u8 target_021a2c80[];
extern u8 target_021a2d24[];
extern u8 target_021a57a6[];
extern u8 target_021a5d24[];
extern u8 target_021cad24[];
extern u8 target_021e7664[];
extern u8 target_021e76ce[];
extern u8 target_021e76d8[];
extern u8 target_021e77e0[];
extern u8 target_021e790c[];
extern u8 CallWithStoredByte_021e7a94[];
extern void CopyTilesWithDefault();
extern void CopyBufferRange();
extern void CallChildVirtual24();
extern void UpdateMicrogameInputAndSimulation();
extern void ApplySpriteIfEnabled();
extern void PlaySoundEffect();
extern void PlaySoundEffectAlt();
extern void ReloadSlotSound();
extern void LoadPaletteResourceAt();
extern void SetupSpriteWithResource();
extern void LoadObjPaletteSlot();
extern void SetSceneLayerParams();
extern void FillTilemapRange();
extern void LoadTileResourceAt();
extern void SetupBgWithResource();
extern void SetWidgetSpritePriority();
extern void SetSpriteAnimationIndex();
extern void SetControlVisibility();
extern void AttachChildToVector_02010eb0();
extern void AttachSpriteWidgetToVector();
extern void SetWidgetListVisibility();
extern void SetSpriteAnimParams();
extern void SetMenuEntryStatus();
extern void SetDailyRecordEntry();
extern void ProcessField116C();
extern void LoadSceneGraphicsData();
extern void CopySceneWidgetState();
extern void NNS_SndPlayerStopSeqByPlayerNo();
extern void ReleaseHandleAlt();
extern void SetSceneTimerFields();
extern void StartSceneRound();
extern void ResetConditionalScenePosition();
extern void SetSceneTrackPitch();
extern void LoadRoundSceneData();
extern void ResetRecordBuffer_021e4e04();
extern void SelectNextRoundEntry();
extern void ShuffleIndexArray();
extern void LoadIntroductoryRoundEntry();

int ReadSceneScrollInput(void)

{
  uchar uVar1;
  uint uVar2;
  
  if (*(u8 *)((*(s32 *)target_021a2c80) + ((u32)target_021a57a6)) != '\x02') {
    switch((*(u32 *)target_021a2c78)) {
    case 9:
      break;
    case 10:
      break;
    case 0xb:
      break;
    case 0xc:
      break;
    case 0xd:
      break;
    default:
      return 0;
    }
  }
  uVar1 = GetInputStateByte810((void *)((u32)target_020c97d8));
  if (uVar1 != '\0') {
    return 1;
  }
  if (*(u8 *)(target_020c975c+0x78)) uVar2=*(u32 *)(target_020c975c+4); else uVar2=0;
  return (uint)((uVar2 & 1) != 0);
}
