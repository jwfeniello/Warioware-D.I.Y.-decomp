/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessScriptOperandWidth main_0200b9d8_usa_operand_width
#define GetUtf8SequenceLength target_020011ec
#define TransferCardData target_0200355c
#define RetryCardCommandB5 target_020038a0
#define ReadCardWithRetry target_02003928
#define GetCardStatus target_02003ab4
#define GetCardStatus_02003acc target_02003acc
#define RetryDeviceTransfer target_02007600
#define RetryCardOperation target_020076b4
#define GetBitmapRowAddress target_020094d4
#define GetTilemapCell target_0200967c
#define SkipTextControlCode_0200b544 target_0200b544
#define NNS_G2dGetNewOamManagerInstanceAsFastTransferMode target_02088b00
#define InitBufferPool target_02089220
#define SetNonNullCallbacks target_02089290
#define NNS_G2dEntryOamManExOam target_020892c4
#define InitThreeSlotsInvalid target_020896ec
#define NNS_G2dLoadImage1DMapping target_02089710
#define GetSubBg0ScreenBase target_02090f70
#define GetSubBg1ScreenBase target_02090fc4
#define OS_IsThreadTerminated target_02093410
#define _s32_div_f target_020b3f68
#define RuntimeU32Div target_020b4174
#define GetTilemapCellAddress target_020099ec
#define G2_GetBG0ScrPtr target_02090f3c
#define G2_GetBG1ScrPtr target_02090f90
#define G2_GetBG2ScrPtr target_02090fe4
#define G2S_GetBG2ScrPtr target_02091068
#define G2_GetBG3ScrPtr target_020910dc
#define G2S_GetBG3ScrPtr target_02091160
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define FlushAndDmaCopy target_02002b00
#define FlushAndStartDmaFill target_02002b4c
#define AcquireDeviceLock target_02007780
#define ReleaseTileBuffer target_02008dec
#define FillBackgroundLayerDma target_02008e38
#define SetTilemapCell target_020094f0
#define SetTilemapCellPalette target_0200952c
#define FillBuffer16Wrapper target_02088a40
#define NNS_G2dApplyOamManagerToHW target_02088df0
#define NNS_G2dResetOamManagerBuffer target_02088ff4
#define ResetRecordPairTable target_020891a4
#define NNS_G2dApplyOamManExToBaseModule target_02089364
#define MTX_ScaleApply22 target_0208f680
#define UnlockCartridge target_02092b9c
#define OS_Sleep target_020936b0
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define DC_InvalidateRange target_02093df0
#define DC_StoreRange target_02093e0c
#define Copy32 target_02095540
#define MemFill32 target_02095568
#define strncpy target_020ab4f0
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
extern int GetUtf8SequenceLength();
extern int TransferCardData();
extern int RetryCardCommandB5();
extern int ReadCardWithRetry();
extern int GetCardStatus();
extern int GetCardStatus_02003acc();
extern int RetryDeviceTransfer();
extern int RetryCardOperation();
extern int GetBitmapRowAddress();
extern int GetTilemapCell();
extern int SkipTextControlCode_0200b544();
extern int NNS_G2dGetNewOamManagerInstanceAsFastTransferMode();
extern int InitBufferPool();
extern int SetNonNullCallbacks();
extern int NNS_G2dEntryOamManExOam();
extern int InitThreeSlotsInvalid();
extern int NNS_G2dLoadImage1DMapping();
extern int GetSubBg0ScreenBase();
extern int GetSubBg1ScreenBase();
extern int OS_IsThreadTerminated();
extern int _s32_div_f();
extern int RuntimeU32Div();
extern unsigned short * GetTilemapCellAddress();
extern void * G2_GetBG0ScrPtr();
extern void * G2_GetBG1ScrPtr();
extern void * G2_GetBG2ScrPtr();
extern void * G2S_GetBG2ScrPtr();
extern void * G2_GetBG3ScrPtr();
extern void * G2S_GetBG3ScrPtr();
extern void AllocWithFlags();
extern void FreeHeapLocked();
extern void FlushAndDmaCopy();
extern void FlushAndStartDmaFill();
extern void AcquireDeviceLock();
extern void ReleaseTileBuffer();
extern void FillBackgroundLayerDma();
extern void SetTilemapCell();
extern void SetTilemapCellPalette();
extern void FillBuffer16Wrapper();
extern void NNS_G2dApplyOamManagerToHW();
extern void NNS_G2dResetOamManagerBuffer();
extern void ResetRecordPairTable();
extern void NNS_G2dApplyOamManExToBaseModule();
extern void MTX_ScaleApply22();
extern void UnlockCartridge();
extern void OS_Sleep();
extern void OS_LockMutex();
extern void OS_UnlockMutex();
extern void DC_InvalidateRange();
extern void DC_StoreRange();
extern void Copy32();
extern void MemFill32();
extern void strncpy();

void  ProcessScriptOperandWidth(int a1, void *a2)
{
  unsigned char *v2;

  if ( a1 == 26 )
  {
    v2 = *((unsigned char **)a2 + 4);
    *((unsigned char **)a2 + 4) = (v2 + *v2) - 1;
    if ( v2[1] == 255 && v2[2] == 0 )
    {
      switch ( v2[4] )
      {
        case 0u:
          *((u32 *)a2 + 7) = 2;
          break;
        case 2u:
          *((u32 *)a2 + 7) = 5;
          break;
        case 3u:
          *((u32 *)a2 + 7) = 8;
          break;
        case 4u:
          *((u32 *)a2 + 7) = 11;
          break;
        default:
          return;
      }
    }
  }
}
