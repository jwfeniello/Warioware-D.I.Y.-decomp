/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearWorkerSlots main_02023c3c_usa_ast
#define CheckWorkerReleased target_02022cec
#define QueueStateTransition target_02023130
#define GetLastConnectionState target_0202324c
#define PollStateFlags target_0202359c
#define GetNetworkStatusFlags target_020249b4
#define NetworkSendPacket target_02024a1c
#define AreEntriesEquivalent target_02024aec
#define IsWorkerEntryFlagSet target_02024ba8
#define ClearTransferFlagsBoth target_02025094
#define IsConnectionReady target_020250c4
#define OS_IsThreadTerminated target_02093410
#define WakeThreadLocked target_020934dc
#define OS_Sleep target_020936b0
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define MemClearWrapper target_02020b8c
#define RequestWorkerUpdate target_02020fe4
#define FreeWorkerPtrIfSet_0202193c target_0202193c
#define FreeWorkerPtrIfSet_02021960 target_02021960
#define FreeWorkerPtrIfSet_02021984 target_02021984
#define FreeWorkerPtrIfSet_020219a8 target_020219a8
#define LookupMappedPair target_02023050
#define SetPendingStateCallback target_020230f0
#define AppendStateSlot target_0202340c
#define AbortConnectionStage target_02023524
#define CancelPendingConnectionOp target_02023970
#define SetConnectionState target_020239dc
#define MarkConnectionStateDone target_02023a14
#define ShiftNetworkQueueEntries target_02023d04
#define AddPendingWorkerEntry target_02023d6c
#define SetSlotPendingCallback target_0202453c
#define ClearWorkerEntryIfFlagged target_020245a0
#define DoNothing_02024660 target_02024660
#define ClearNetworkBuffer target_02024664
#define MarkSlotPending target_02024700
#define UpdateLocalEntryState target_02024728
#define StartConnectionStage target_020248b0
#define RefreshLocalEntry target_02024900
#define UpdateStateBusyFlag target_020262cc
#define MemFill32_0209561c target_0209561c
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
extern s32 CheckWorkerReleased();
extern s32 QueueStateTransition();
extern s32 GetLastConnectionState();
extern s32 PollStateFlags();
extern s32 GetNetworkStatusFlags();
extern s32 NetworkSendPacket();
extern s32 AreEntriesEquivalent();
extern s32 IsWorkerEntryFlagSet();
extern s32 ClearTransferFlagsBoth();
extern s32 IsConnectionReady();
extern s32 OS_IsThreadTerminated();
extern s32 WakeThreadLocked();
extern s32 OS_Sleep();
extern s32 DisableIrq();
extern s32 SetIrqDisableBit();
extern u32 target_020b7a0c;
extern u32 target_020b7a3c;
extern u32 target_020b7a7c;
extern void MemClearWrapper();
extern void RequestWorkerUpdate();
extern void FreeWorkerPtrIfSet_0202193c();
extern void FreeWorkerPtrIfSet_02021960();
extern void FreeWorkerPtrIfSet_02021984();
extern void FreeWorkerPtrIfSet_020219a8();
extern void LookupMappedPair();
extern void SetPendingStateCallback();
extern void AppendStateSlot();
extern void AbortConnectionStage();
extern void CancelPendingConnectionOp();
extern void SetConnectionState();
extern void MarkConnectionStateDone();
extern void target_02023c3c();
extern void ShiftNetworkQueueEntries();
extern void AddPendingWorkerEntry();
extern void SetSlotPendingCallback();
extern void ClearWorkerEntryIfFlagged();
extern void DoNothing_02024660();
extern void ClearNetworkBuffer();
extern void MarkSlotPending();
extern void UpdateLocalEntryState();
extern void StartConnectionStage();
extern void RefreshLocalEntry();
extern void UpdateStateBusyFlag();
extern void MemFill32_0209561c();


void ClearWorkerSlots(undefined *arg0)
{
  unsigned int new_var;
  int iVar1;
  int iVar2;
  iVar1 = 0;
  do
  {
    *((undefined4 *) ((arg0 + (iVar1 * 4)) + 0xf9c)) = 0;
    new_var = iVar1 * 4;
    iVar2 = iVar1 + 1;
    *((undefined4 *) ((arg0 + new_var) + 0xfac)) = 0;
    iVar1 = iVar2;
  }
  while (iVar2 < 4);
  *((undefined4 *) (arg0 + 0xf80)) = 0;
  return;
}



