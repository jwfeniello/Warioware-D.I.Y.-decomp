/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RetryCardOperation main_020076b4_usa_condition
#define AcquireDeviceLock target_02007780
#define UnlockCartridge target_02092b9c
#define RetryCardCommandB5 target_020038a0
#define GetCardStatus_02003acc target_02003acc
#define SendCardCommandWaitReady target_02002c04
#define SendCardCommandWaitIdle target_02002c48
#define WriteCardCommand target_02002c8c
#define ReadCardResponseWords target_02002e78
#define WriteCardPages target_02002efc
#define WaitCardReadStatus target_02003274
#define PollCardTransfer target_02003314
#define PollOrStartCardRead target_020033c8
#define CheckCardTransferWithError target_02003418
#define PollCardTransferStep target_02003474
#define TransferCardData target_0200355c
#define ReadCardWithRetry target_02003928
#define GetCardStatus target_02003ab4
#define RetryDeviceTransfer target_02007600
#define FindBlockPLTTAndInit target_02088554
#define AllocNextFreeSlot target_0208dce0
#define IsIdle target_0208dea0
#define NNS_SndArcPlayerSetup target_0208e894
#define AllocLowestFreeLockId target_02092c0c
#define OS_IsThreadTerminated target_02093410
#define GetField70 target_020936a8
#define OS_Sleep target_020936b0
#define CreateHeapInRegion target_0208db34
#define CardReadStatusByte target_02003068
#define LoadFile target_02001304
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define FlushAndDmaCopy target_02002b00
#define EnqueueDmaRequest target_02002b8c
#define SendCardCommand82 target_02003054
#define SendCardCommand85 target_020030a0
#define SendCardCommand8B target_020030b4
#define SendCardCommand84 target_020030e8
#define ReadCardHeaderMemoryInfo target_02003110
#define SetBg0Control target_02004b64
#define SetBg1Control target_02004b98
#define SetBg2ControlText target_02004bcc
#define SetBg3ControlAffine target_02004bf8
#define SetBg2ControlAffine target_02004c24
#define SetBg3ControlBitmap target_02004c50
#define SetSubBg0Control target_02004c7c
#define SetSubBg1Control target_02004cb0
#define SetSubBg2ControlText target_02004ce4
#define SetSubBg3ControlAffine target_02004d10
#define SetSubBg2ControlAffine target_02004d3c
#define SetSubBg3ControlBitmap target_02004d68
#define AlignSoundBuffer target_02005ca0
#define FreeSoundDataBuffers target_02005e68
#define StopSoundAndFreeBuffer target_020061c8
#define AllocDynamicBuffer target_02007994
#define LoadPaletteData target_02007a08
#define ShutdownSoundSystem target_0208beb4
#define CallSendSoundCommand17 target_0208bf6c
#define ClearWord target_0208c33c
#define NNS_SndArcInit target_0208d440
#define ReleaseHandle_0208dba4 target_0208dba4
#define NNS_SndHeapLoadState target_0208dd2c
#define StartSoundStreamThread target_0208eff8
#define SetSoundParamsLocked target_0208f148
#define HwDivide64ThenConvert target_0208f6d8
#define GX_SetGraphicsMode target_0208fdc8
#define SetSubBgMode target_0208fe30
#define EncodeSignedBrightness target_0208fe4c
#define G2x_SetBGyAffine_ target_02091324
#define BuildWindowControl target_020913d4
#define SetDisplayBlendParams target_02091418
#define LockCartridge target_02092b80
#define TryLockCartridge target_02092bb8
#define ClearQuad_02093bcc target_02093bcc
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define DC_InvalidateRange target_02093df0
#define DC_StoreRange target_02093e0c
#define DC_FlushRange target_02093e28
#define MI_DmaFill32 target_02094eec
#define MI_DmaCopy32 target_02094f6c
#define MI_DmaFill16 target_02094fdc
#define MI_DmaCopy16 target_0209505c
#define MI_StopDma target_0209528c
#define DmaFillWords32 target_02095408
#define DmaFillHalfwords16 target_02095468
#define Copy32 target_02095540
#define MemFill32 target_02095568
#define MemCopy32 target_020955c4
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
extern s32 SendCardCommandWaitReady();
extern s32 SendCardCommandWaitIdle();
extern s32 WriteCardCommand();
extern s32 ReadCardResponseWords();
extern s32 WriteCardPages();
extern s32 WaitCardReadStatus();
extern s32 PollCardTransfer();
extern s32 PollOrStartCardRead();
extern s32 CheckCardTransferWithError();
extern s32 PollCardTransferStep();
extern s32 TransferCardData();
extern s32 RetryCardCommandB5();
extern s32 ReadCardWithRetry();
extern s32 GetCardStatus();
extern s32 GetCardStatus_02003acc();
extern s32 RetryDeviceTransfer();
extern s32 target_020076b4();
extern s32 FindBlockPLTTAndInit();
extern s32 AllocNextFreeSlot();
extern s32 IsIdle();
extern s32 NNS_SndArcPlayerSetup();
extern s32 AllocLowestFreeLockId();
extern s32 OS_IsThreadTerminated();
extern s32 GetField70();
extern s32 OS_Sleep();
extern u32 CreateHeapInRegion();
extern u8 CardReadStatusByte();
extern u8 target_020b7500[];
extern u8 target_020b7508[];
extern u8 target_020b7520[];
extern u8 target_020bfef8[];
extern u8 target_020bff18[];
extern u8 target_020bff34[];
extern u8 target_020c88a4[];
extern u8 target_020c94a8[];
extern u8 target_020c94b8[];
extern u8 target_0219f120[];
extern u8 target_0219f920[];
extern u8 target_021d4680[];
extern u8 target_04000000[];
extern u8 target_04000006[];
extern u8 target_04000008[];
extern u8 target_0400000a[];
extern u8 target_0400000c[];
extern u8 target_0400000e[];
extern u8 target_04000010[];
extern u8 target_04000014[];
extern u8 target_04000018[];
extern u8 target_0400001c[];
extern u8 target_04000040[];
extern u8 target_04000042[];
extern u8 target_04000044[];
extern u8 target_04000046[];
extern u8 target_04000048[];
extern u8 target_0400004a[];
extern u8 target_04000050[];
extern u8 target_040001a1[];
extern u8 target_040001a4[];
extern u8 target_040001a8[];
extern u8 target_040001a9[];
extern u8 target_040001aa[];
extern u8 target_040001ab[];
extern u8 target_040001ac[];
extern u8 target_040001ad[];
extern u8 target_040001ae[];
extern u8 target_040001af[];
extern u8 target_04001000[];
extern u8 target_04001008[];
extern u8 target_0400100a[];
extern u8 target_0400100c[];
extern u8 target_0400100e[];
extern u8 target_04001010[];
extern u8 target_04001014[];
extern u8 target_04001018[];
extern u8 target_0400101c[];
extern u8 target_04001040[];
extern u8 target_04001042[];
extern u8 target_04001044[];
extern u8 target_04001046[];
extern u8 target_04001048[];
extern u8 target_0400104a[];
extern u8 target_04001050[];
extern u8 target_04100010[];
extern void LoadFile();
extern void AllocWithFlags();
extern void FreeHeapLocked();
extern void FlushAndDmaCopy();
extern void EnqueueDmaRequest();
extern void SendCardCommand82();
extern void SendCardCommand85();
extern void SendCardCommand8B();
extern void SendCardCommand84();
extern void ReadCardHeaderMemoryInfo();
extern void SetBg0Control();
extern void SetBg1Control();
extern void SetBg2ControlText();
extern void SetBg3ControlAffine();
extern void SetBg2ControlAffine();
extern void SetBg3ControlBitmap();
extern void SetSubBg0Control();
extern void SetSubBg1Control();
extern void SetSubBg2ControlText();
extern void SetSubBg3ControlAffine();
extern void SetSubBg2ControlAffine();
extern void SetSubBg3ControlBitmap();
extern void AlignSoundBuffer();
extern void FreeSoundDataBuffers();
extern void StopSoundAndFreeBuffer();
extern void AcquireDeviceLock();
extern void AllocDynamicBuffer();
extern void LoadPaletteData();
extern void ShutdownSoundSystem();
extern void CallSendSoundCommand17();
extern void ClearWord();
extern void NNS_SndArcInit();
extern void ReleaseHandle_0208dba4();
extern void NNS_SndHeapLoadState();
extern void StartSoundStreamThread();
extern void SetSoundParamsLocked();
extern void HwDivide64ThenConvert();
extern void GX_SetGraphicsMode();
extern void SetSubBgMode();
extern void EncodeSignedBrightness();
extern void G2x_SetBGyAffine_();
extern void BuildWindowControl();
extern void SetDisplayBlendParams();
extern void LockCartridge();
extern void UnlockCartridge();
extern void TryLockCartridge();
extern void ClearQuad_02093bcc();
extern void OS_LockMutex();
extern void OS_UnlockMutex();
extern void DC_InvalidateRange();
extern void DC_StoreRange();
extern void DC_FlushRange();
extern void MI_DmaFill32();
extern void MI_DmaCopy32();
extern void MI_DmaFill16();
extern void MI_DmaCopy16();
extern void MI_StopDma();
extern void DmaFillWords32();
extern void DmaFillHalfwords16();
extern void Copy32();
extern void MemFill32();
extern void MemCopy32();

int RetryCardOperation(undefined *arg0)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  for (iVar2 = 0; iVar2 < 0x10; iVar2 = iVar2 + 1) {
    AcquireDeviceLock(arg0);
    iVar1 = GetCardStatus_02003acc();
    UnlockCartridge(*(uint *)(arg0 + 0x10cc) & 0xffff);
    if (iVar1 == 0) break;
    AcquireDeviceLock(arg0);
    RetryCardCommandB5();
    UnlockCartridge(*(uint *)(arg0 + 0x10cc) & 0xffff);
  }
  {
      int choice;
      switch (iVar1) {
      default:
          choice = 0;
          break;
      case 0:
          choice = 1;
          break;
      }
      return choice;
  }
}
