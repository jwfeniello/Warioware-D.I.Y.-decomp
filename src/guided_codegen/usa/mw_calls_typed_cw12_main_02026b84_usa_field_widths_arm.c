/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleLidStateChange main_02026b84_usa_field_widths
#define RetryCardOperation target_020076b4
#define FsSyncCall_ba88 target_0209bb10
#define PM_GetBackLight target_0209bc84
#define PM_SetLCDPower target_0209c234
#define ForwardLidCall_02006238 target_02006238
#define DisableDisplayCaptureMode target_0208fd44
#define ReadMicSamples target_02017914
#define GetPendingByteCount target_02018be8
#define GetPoolElement target_0201aa14
#define GetNetworkStatusFlags target_020249b4
#define IsObjectSlotUsed target_02030964
#define AllocNextFreeSlot target_0208dce0
#define IsIdle target_0208dea0
#define AllocLowestFreeLockId target_02092c0c
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define FS_OpenFile target_02098d78
#define FileResetSeekState target_02098dc0
#define GetObjectAnimationByte target_02030fec
#define UpdateAttachedObjectPositions target_01ffd420
#define PlaceMicrogameObjectInRegion target_01ffd5a8
#define DrawMicrogameObjectFrame target_01ffdbdc
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define ReadCardHeaderMemoryInfo target_02003110
#define ApplySpriteOnce target_02005bbc
#define AcquireDeviceLock target_02007780
#define DetectPitch target_02017ba8
#define AdvanceSampleRingBuffer target_02017e8c
#define ReleaseChannelSlotByPointer target_02019b7c
#define ReleaseAllChannelSlots target_02019bd4
#define ResetChannelSlots target_0201a040
#define FreeChannelBuffers_0201a950 target_0201a950
#define FreeChannelBuffers_0201ac50 target_0201ac50
#define CallChannelFreeCallback target_0201e2ac
#define MemClearWrapper target_02020b8c
#define ActivateButtonAndPlaySound target_02037bd4
#define NNS_SndHeapLoadState target_0208dd2c
#define UnlockCartridge target_02092b9c
#define ClearQuad_02093bcc target_02093bcc
#define MemFill32 target_02095568
#define MemFill32_0209561c target_0209561c
#define InitFileHandle target_02098a98
#define ClampInt_021e4664 target_021e4664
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
extern s32 RetryCardOperation();
extern s32 ReadMicSamples();
extern s32 GetPendingByteCount();
extern s32 GetPoolElement();
extern s32 GetNetworkStatusFlags();
extern s32 IsObjectSlotUsed();
extern s32 AllocNextFreeSlot();
extern s32 IsIdle();
extern s32 AllocLowestFreeLockId();
extern s32 DisableIrq();
extern s32 SetIrqDisableBit();
extern s32 FS_OpenFile();
extern s32 FileResetSeekState();
extern s32 FsSyncCall_ba88();
extern s32 PM_GetBackLight();
extern s32 PM_SetLCDPower();
extern s32 target_020a1f60();
extern s32 target_020a2450();
extern s32 target_020b3d50();
extern s32 target_02244e78();
extern u32 target_020a1ee0();
extern u8 GetObjectAnimationByte();
extern u8 target_020ca010[];
extern u8 target_0219f920[];
extern u8 target_021a2b34[];
extern u8 target_0224f604[];
extern u8 target_022557c0[];
extern u8 target_04001000[];
extern void UpdateAttachedObjectPositions();
extern void PlaceMicrogameObjectInRegion();
extern void DrawMicrogameObjectFrame();
extern void AllocWithFlags();
extern void FreeHeapLocked();
extern void ReadCardHeaderMemoryInfo();
extern void ApplySpriteOnce();
extern void ForwardLidCall_02006238();
extern void AcquireDeviceLock();
extern void DetectPitch();
extern void AdvanceSampleRingBuffer();
extern void ReleaseChannelSlotByPointer();
extern void ReleaseAllChannelSlots();
extern void ResetChannelSlots();
extern void FreeChannelBuffers_0201a950();
extern void FreeChannelBuffers_0201ac50();
extern void CallChannelFreeCallback();
extern void MemClearWrapper();
extern void ActivateButtonAndPlaySound();
extern void NNS_SndHeapLoadState();
extern void DisableDisplayCaptureMode();
extern void UnlockCartridge();
extern void ClearQuad_02093bcc();
extern void MemFill32();
extern void MemFill32_0209561c();
extern void InitFileHandle();
extern void ClampInt_021e4664();

int HandleLidStateChange(int arg0)

{
  int iVar1;
  uint uVar2;
  int iStack_10;
  int iStack_c;
  
  RetryCardOperation((undefined *)((u32)target_0219f920));
  if (((u32)*(u8 *)(arg0 + 5) << 25) >> 31 != 0) {
    ForwardLidCall_02006238(((u32)target_020ca010),1);
  }
  iVar1 = PM_GetBackLight((int)&iStack_c,(int)&iStack_10);
  if (iVar1 == 0) {
    *(u8 *)(arg0 + 6) = iStack_c == 1;
    *(u8 *)(arg0 + 7) = iStack_10 == 1;
    FsSyncCall_ba88(2,0);
  }
  else {
    *(undefined1 *)(arg0 + 6) = 0;
    *(undefined1 *)(arg0 + 7) = 0;
  }
  DisableDisplayCaptureMode();
  (*(u32 *)target_04001000) = (*(u32 *)target_04001000) & 0xfffeffff;
  if (((u32)*(u8 *)(arg0 + 5) << 28) >> 31 != 0) {
    PM_SetLCDPower(0);
    *(byte *)(arg0 + 5) = *(byte *)(arg0 + 5) | 0x10;
  }
  *(undefined1 *)(arg0 + 4) = 1;
  uVar2 = *(byte *)(arg0 + 5) & 0xfffffffe;
  *(char *)(arg0 + 5) = (char)uVar2;
  return uVar2;
}
