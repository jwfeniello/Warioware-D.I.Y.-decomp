/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTouchPlayback main_02005ae8_usa_recovered_types
#define TransferCardData target_0200355c
#define RetryCardCommandB5 target_020038a0
#define ReadCardWithRetry target_02003928
#define GetCardStatus target_02003ab4
#define GetCardStatus_02003acc target_02003acc
#define RetryDeviceTransfer target_02007600
#define RetryCardOperation target_020076b4
#define GetTiledPixelAddress_0200811c target_0200811c
#define GetTilemapCell target_0200967c
#define AllocNextFreeSlot target_0208dce0
#define IsIdle target_0208dea0
#define PlaySoundById target_0208e930
#define AllocLowestFreeLockId target_02092c0c
#define OS_IsThreadTerminated target_02093410
#define GetField70 target_020936a8
#define OS_Sleep target_020936b0
#define RuntimeU32Div target_020b4174
#define CreateHeapInRegion target_0208db34
#define GetTilemapCellAddress target_020099ec
#define AllocWithFlags target_02002730
#define FlushAndDmaCopy target_02002b00
#define FlushAndStartDmaFill target_02002b4c
#define ReadCardHeaderMemoryInfo target_02003110
#define CopyHalfwordQuad target_02004fdc
#define AlignSoundBuffer target_02005ca0
#define FreeSoundDataBuffers target_02005e68
#define AcquireDeviceLock target_02007780
#define ReleaseTileBuffer target_02008dec
#define SetTilemapCell target_020094f0
#define SetTilemapCellPalette target_0200952c
#define ProcessSoundUpdateLocked target_0208bf3c
#define ClearWord target_0208c33c
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndHeapLoadState target_0208dd2c
#define LockCartridge target_02092b80
#define UnlockCartridge target_02092b9c
#define TryLockCartridge target_02092bb8
#define ClearQuad_02093bcc target_02093bcc
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define DC_InvalidateRange target_02093df0
#define DC_StoreRange target_02093e0c
#define Copy32 target_02095540
#define MemFill32 target_02095568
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
extern int TransferCardData();
extern int RetryCardCommandB5();
extern int ReadCardWithRetry();
extern int GetCardStatus();
extern int GetCardStatus_02003acc();
extern int RetryDeviceTransfer();
extern int RetryCardOperation();
extern int GetTiledPixelAddress_0200811c();
extern int GetTilemapCell();
extern int AllocNextFreeSlot();
extern int IsIdle();
extern int PlaySoundById();
extern int AllocLowestFreeLockId();
extern int OS_IsThreadTerminated();
extern int GetField70();
extern int OS_Sleep();
extern int RuntimeU32Div();
extern unsigned int CreateHeapInRegion();
extern unsigned short * GetTilemapCellAddress();
extern void AllocWithFlags();
extern void FlushAndDmaCopy();
extern void FlushAndStartDmaFill();
extern void ReadCardHeaderMemoryInfo();
extern void CopyHalfwordQuad();
extern void AlignSoundBuffer();
extern void FreeSoundDataBuffers();
extern void AcquireDeviceLock();
extern void ReleaseTileBuffer();
extern void SetTilemapCell();
extern void SetTilemapCellPalette();
extern void ProcessSoundUpdateLocked();
extern void ClearWord();
extern void NNS_SndPlayerSetVolume();
extern void NNS_SndHeapLoadState();
extern void LockCartridge();
extern void UnlockCartridge();
extern void TryLockCartridge();
extern void ClearQuad_02093bcc();
extern void OS_LockMutex();
extern void OS_UnlockMutex();
extern void DC_InvalidateRange();
extern void DC_StoreRange();
extern void Copy32();
extern void MemFill32();

void  StartTouchPlayback(void *a1, int a2, int a3, int a4, int a5, int a6)
{
  int i; 
  int v7; 
  unsigned short v8; 
  int v9; 

  for ( i = 0; i < a3; ++i )
  {
    v7 = 8 * i;
    v8 = *(u16 *)(a2 + 8 * i);
    v9 = a2 + 8 * i;
    *(u16 *)(a2 + v7) = v8 + a5;
    *(u16 *)(v9 + 2) += a6;
  }
  *((u32 *)a1 + 519) = a2;
  *((u32 *)a1 + 520) = 0;
  *((u32 *)a1 + 521) = a3;
  *((u32 *)a1 + 522) = a4;
  *((u32 *)a1 + 517) = 1;
}
