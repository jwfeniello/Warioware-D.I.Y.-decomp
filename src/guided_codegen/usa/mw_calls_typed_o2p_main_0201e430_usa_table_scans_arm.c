/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetLastChannelState main_0201e430_usa_table_scans
#define QueueChannelTransition target_0201e300
#define HasChannelEntries target_0201e46c
#define HasChannelRequest target_0201e4a8
#define FitsChannelPacketSize target_0201f358
#define SendWirelessTouchCommand target_0201f3d4
#define IsTransferIdleState target_02022f04
#define QueueStateTransition target_02023130
#define GetLastConnectionState target_0202324c
#define AllocWorkerBufferAligned target_020261ac
#define WakeThreadLocked target_020934dc
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define WM_Init target_0209dde0
#define WM_SetPortCallback target_0209e784
#define GetTouchPanelStatus target_0209eabc
#define WM_SetGameInfo target_020a0924
#define SendWirelessCommand30 target_020a0a8c
#define GetReceiveBufferSize target_0201d3ec
#define GetSendBufferSize target_0201d454
#define GetChannelBuffer target_0201eb90
#define MemCopyWrapper target_0201856c
#define ResetChannelManagerSlots target_02019f64
#define FreeChannelPtrIfSet_0201a9a0 target_0201a9a0
#define FreeChannelPtrIfSet_0201a9c4 target_0201a9c4
#define CompleteChannelRequest target_0201c3f8
#define LookupChannelCallback target_0201d52c
#define InitDefaultChannelConfig target_0201d7d0
#define RequestChannelDrain target_0201dbf8
#define UpdateChannelState target_0201e4dc
#define ClearChannelPendingFlags target_0201eab0
#define ResetChannelEntry target_0201eb48
#define UpdateChannelPendingFlag target_0201ebe0
#define AppendChannelEntry target_0201edc4
#define FlagChannelEventMatch target_0201eef0
#define FlagChannelEventPending target_0201ef1c
#define RequestChannelState target_0201ef74
#define CopyConnectionSlotData target_0201f248
#define CloseConnectionSlot target_0201f2f0
#define Wireless_HandleChannelEvent target_0201fc64
#define Wireless_HandleLinkEvent target_0201fea0
#define Wireless_HandleChannelReplyFlags target_0201ff44
#define MemClearWrapper target_02020b8c
#define CopySessionRecord target_02022510
#define UpdateNetworkWorkerRequest target_020225b4
#define RunQueuedStateTransitions target_02023280
#define CancelPendingConnectionOp target_02023970
#define StartPendingConnectionOp target_02023ab0
#define UpdatePendingOperation target_02025334
#define UpdateBackgroundOperation target_02025da4
#define CallWorkerFreeCallback target_0202621c
#define UpdateStateBusyFlag target_020262cc
#define MemCopyAsm target_020956d8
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
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
  return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
  return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) { return (u32)(((u64)a * b) >> 32); }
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
#define CARRY4(a, b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a, b)                                                         \
  (((((u32)(a) ^ (u32)(b)) & ((u32)(a) - (u32)(b) ^ (u32)(a))) >> 31) != 0)
#define SCARRY4(a, b)                                                          \
  (((((u32)(a) ^ (u32)(b)) ^ 0xffffffffu) &                                    \
    ((u32)(a) + (u32)(b) ^ (u32)(a))) >>                                       \
   31)
#define CONCAT11(a, b) (((u16)(u8)(a) << 8) | (u8)(b))
#define CONCAT22(a, b) (((u32)(u16)(a) << 16) | (u16)(b))
#define CONCAT44(a, b) (((u64)(u32)(a) << 32) | (u32)(b))
extern s32 QueueChannelTransition();
extern s32 target_0201e430();
extern s32 HasChannelEntries();
extern s32 HasChannelRequest();
extern s32 FitsChannelPacketSize();
extern s32 SendWirelessTouchCommand();
extern s32 IsTransferIdleState();
extern s32 QueueStateTransition();
extern s32 GetLastConnectionState();
extern s32 AllocWorkerBufferAligned();
extern s32 WakeThreadLocked();
extern s32 DisableIrq();
extern s32 SetIrqDisableBit();
extern s32 WM_Init();
extern s32 WM_SetPortCallback();
extern s32 GetTouchPanelStatus();
extern s32 WM_SetGameInfo();
extern s32 SendWirelessCommand30();
extern u16 GetReceiveBufferSize();
extern u16 GetSendBufferSize();
extern u32 target_020b781c;
extern u32 target_020b7820;
extern u32 target_020b7824;
extern void *GetChannelBuffer();
extern void MemCopyWrapper();
extern void ResetChannelManagerSlots();
extern void FreeChannelPtrIfSet_0201a9a0();
extern void FreeChannelPtrIfSet_0201a9c4();
extern void CompleteChannelRequest();
extern void LookupChannelCallback();
extern void InitDefaultChannelConfig();
extern void RequestChannelDrain();
extern void UpdateChannelState();
extern void ClearChannelPendingFlags();
extern void ResetChannelEntry();
extern void UpdateChannelPendingFlag();
extern void AppendChannelEntry();
extern void FlagChannelEventMatch();
extern void FlagChannelEventPending();
extern void RequestChannelState();
extern void CopyConnectionSlotData();
extern void CloseConnectionSlot();
extern void Wireless_HandleChannelEvent();
extern void Wireless_HandleLinkEvent();
extern void Wireless_HandleChannelReplyFlags();
extern void MemClearWrapper();
extern void CopySessionRecord();
extern void UpdateNetworkWorkerRequest();
extern void RunQueuedStateTransitions();
extern void CancelPendingConnectionOp();
extern void StartPendingConnectionOp();
extern void UpdatePendingOperation();
extern void UpdateBackgroundOperation();
extern void CallWorkerFreeCallback();
extern void UpdateStateBusyFlag();
extern void MemCopyAsm();

int GetLastChannelState(undefined *arg0)

{
  int iVar1;
  int iVar2;
  int iVar3;

  iVar3 = 0;
  iVar2 = *(int *)(arg0 + 0x2378);
  for (iVar3 = 0; iVar3 < 16; iVar3++) {
    int entry = *(int *)(arg0 + iVar3 * 4 + 0x237c);
    if (entry == 11)
      break;
    iVar2 = entry;
  }
  return iVar2;
}
