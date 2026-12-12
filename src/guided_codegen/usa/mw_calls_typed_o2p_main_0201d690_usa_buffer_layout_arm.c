/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AlignChannelBuffers main_0201d690_usa_buffer_layout
#define FindChannelSlotById target_0201bf60
#define IsSendSlotComplete target_020188dc
#define GetPendingByteCount target_02018be8
#define ConsumePendingFlag target_02018c2c
#define RegisterChannelItem target_020199fc
#define IsChannelRegistered target_02019c30
#define GetPoolEntryInfo target_0201aaec
#define HasAvailableChannelEntries target_0201b138
#define ClaimChannelEntries target_0201b1b0
#define AreOwnedChannelEntriesReady target_0201b250
#define GetChannelEntryForType target_0201b4fc
#define ComputeChannelMask target_0201c684
#define GetPacketType target_0201d344
#define FitsChannelPacketSize target_0201f358
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define GetReceiveBufferSize target_0201d3ec
#define GetSendBufferSize target_0201d454
#define GetActiveChannelMask_0201996c target_0201996c
#define GetPacketNibble target_0201d380
#define GetPacketHighByte target_0201d360
#define CopyChannelRecord target_020196a0
#define GetChannelBuffer target_0201eb90
#define MemCopyWrapper target_0201856c
#define ResetChannelRequest target_020186dc
#define AssertChannelStateMatches target_02018744
#define SetChannelSlotMode target_02018774
#define SetChannelStateActive target_020187e4
#define ClampChannelLength target_02018934
#define SetRecordBlockField30 target_02018c00
#define ReleaseChannelSlotByPointer target_02019b7c
#define CloseChannelSlotsForOwner target_02019e10
#define ResetChannelManagerSlots target_02019f64
#define FreeChannelPtrIfSet_0201a9a0 target_0201a9a0
#define FreeChannelPtrIfSet_0201a9c4 target_0201a9c4
#define AdvanceSlotQueue target_0201ab54
#define ClearChannelEntryStruct target_0201aed4
#define RemoveChannelEntryAt target_0201b0d4
#define RemoveOwnedChannelEntries target_0201b298
#define ClearChannelRecord target_0201b554
#define SetRecordAndSize target_0201b79c
#define EnqueueChannelRecord target_0201b9c4
#define QueueCloseChannelRecord target_0201bc50
#define EnqueueClaimRecord target_0201bcfc
#define EnqueueChannelRecordType7 target_0201bd40
#define QueueChannelEventRecord target_0201bd80
#define EnqueueChannelPacketRecord target_0201bde8
#define UpdateChannelRecordQueue_0201bfc8 target_0201bfc8
#define HandleChannelPacketCommand target_0201c1dc
#define NextSequenceNumber target_0201c338
#define ClearChannelEntry target_0201c3ac
#define ClearAllChannelEntries target_0201c3c8
#define MarkChannelEntryAckBits target_0201c868
#define ReceiveChannelPacketData target_0201ce00
#define ReceiveChannelPacket target_0201d00c
#define InitDefaultChannelConfig target_0201d7d0
#define RequestChannelDrain target_0201dbf8
#define UpdateChannelState target_0201e4dc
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
extern s32 * FindChannelSlotById();
extern s32 IsSendSlotComplete();
extern s32 GetPendingByteCount();
extern s32 ConsumePendingFlag();
extern s32 RegisterChannelItem();
extern s32 IsChannelRegistered();
extern s32 GetPoolEntryInfo();
extern s32 HasAvailableChannelEntries();
extern s32 ClaimChannelEntries();
extern s32 AreOwnedChannelEntriesReady();
extern s32 GetChannelEntryForType();
extern s32 ComputeChannelMask();
extern s32 GetPacketType();
extern s32 FitsChannelPacketSize();
extern s32 DisableIrq();
extern s32 SetIrqDisableBit();
extern u16 GetReceiveBufferSize();
extern u16 GetSendBufferSize();
extern u32 GetActiveChannelMask_0201996c();
extern u32 GetPacketNibble();
extern u8 GetPacketHighByte();
extern u8 target_020b76cc[];
extern u8 target_020b76d4[];
extern u8 target_020c0918[];
extern u8 target_020c0920[];
extern u8 target_021a2b34[];
extern void * CopyChannelRecord();
extern void * GetChannelBuffer();
extern void MemCopyWrapper();
extern void ResetChannelRequest();
extern void AssertChannelStateMatches();
extern void SetChannelSlotMode();
extern void SetChannelStateActive();
extern void ClampChannelLength();
extern void SetRecordBlockField30();
extern void ReleaseChannelSlotByPointer();
extern void CloseChannelSlotsForOwner();
extern void ResetChannelManagerSlots();
extern void FreeChannelPtrIfSet_0201a9a0();
extern void FreeChannelPtrIfSet_0201a9c4();
extern void AdvanceSlotQueue();
extern void ClearChannelEntryStruct();
extern void RemoveChannelEntryAt();
extern void RemoveOwnedChannelEntries();
extern void ClearChannelRecord();
extern void SetRecordAndSize();
extern void EnqueueChannelRecord();
extern void QueueCloseChannelRecord();
extern void EnqueueClaimRecord();
extern void EnqueueChannelRecordType7();
extern void QueueChannelEventRecord();
extern void EnqueueChannelPacketRecord();
extern void UpdateChannelRecordQueue_0201bfc8();
extern void HandleChannelPacketCommand();
extern void NextSequenceNumber();
extern void ClearChannelEntry();
extern void ClearAllChannelEntries();
extern void MarkChannelEntryAckBits();
extern void ReceiveChannelPacketData();
extern void ReceiveChannelPacket();
extern void InitDefaultChannelConfig();
extern void RequestChannelDrain();
extern void UpdateChannelState();

void AlignChannelBuffers(undefined *arg0)

{
  *(uint *)(arg0 + 0xe0) = (uint)(arg0 + 0x1f) & 0xffffffe0;
  u8 * p=(u8 *)(arg0 + 0xe4);
  *(uint *)(arg0 + 0x124) = (u32)(p + 31) & 0xffffffe0;
  return;
}
