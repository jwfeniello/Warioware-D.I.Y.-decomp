/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetChannelManagerSlots main_02019f64_usa_operand_order
#define ReleaseChannelSlotByPointer target_02019b7c
#define ReleaseAllChannelSlots target_02019bd4
#define ResetChannelSlots target_0201a040
#define FreeChannelBuffers_0201a950 target_0201a950
#define FreeChannelBuffers_0201ac50 target_0201ac50
#define CallChannelFreeCallback target_0201e2ac
#define GetUtf8SequenceLength target_020011ec
#define GetTextMaxLineWidth target_0200b738
#define ReadMicSamples target_02017914
#define GetIndexedBlockAddress target_02018a0c
#define IsBlockReadComplete target_02018ba0
#define GetPendingByteCount target_02018be8
#define DestructBlockBase_02019878 target_02019878
#define GetPoolElement target_0201aa14
#define GetEncodedRecordSize target_0201bebc
#define ComputeChannelMask target_0201c684
#define IsWirelessPeerIdle target_0201d4bc
#define HasPendingChannelRequests target_0201d4f8
#define AllocChannelBufferAligned target_0201e23c
#define ReturnZero_02093934 target_02093934
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define GetSharedMicWord target_0209b2dc
#define WM_SetMPDataToPortEx target_0209f914
#define Abs_020a7c48 target_020a7c48
#define ByteSwap16 target_02019234
#define GetChannelSlotValue target_0201a64c
#define GetReceiveBufferSize target_0201d3ec
#define GetSendBufferSize target_0201d454
#define CopyBoundedBytes target_02018578
#define ClampBlockSizeA target_020189dc
#define ClampBlockSizeB target_02018d64
#define GetEncodeChunkSize target_02018dc0
#define GetDecodeChunkSize target_0201966c
#define GetActiveChannelMask_0201996c target_0201996c
#define AppendRecordBytes target_0201c350
#define FX_Sqrt target_0208f6f8
#define GetRingBufferEntry target_02018080
#define EstimateMode target_020180a4
#define CopyChannelRecord target_020196a0
#define ConstructChannelObject target_020196e4
#define ConstructChannel target_02019710
#define SelectNextItem target_0201c9d4
#define AllocWithFlags target_02002730
#define MeasureMessageGlyph target_0200b7d4
#define ResetScrollState target_02017330
#define TickTicker target_02017370
#define DrawOrientedText target_020175e4
#define FreeSampleBuffer target_02017828
#define SetMicSamplingRate target_02017858
#define InvalidateAndCopySamples target_02017a84
#define ResetPitchDetector target_02017b60
#define DetectPitch target_02017ba8
#define AdvanceSampleRingBuffer target_02017e8c
#define PushRingBufferByte target_02017ef0
#define MemCopyWrapper target_0201856c
#define ResetChannelRequest target_020186dc
#define SetChannelSlotMode target_02018774
#define SetChannelStateActive target_020187e4
#define ClampChannelLength target_02018934
#define SetBlockSizeClamped target_02018b30
#define SetRecordBlockField30 target_02018c00
#define PackNibbleIntoHalfword target_0201a67c
#define PackByteIntoHalfword target_0201a6dc
#define StoreSwappedHalfword target_0201a73c
#define ClearFields0CTo14 target_0201a85c
#define AllocateAlignedBuffers target_0201a870
#define FreeChannelPtrIfSet_0201a9a0 target_0201a9a0
#define FreeChannelPtrIfSet_0201a9c4 target_0201a9c4
#define ResetSlotQueue target_0201a9e8
#define ClearChannelSlots target_0201abac
#define InitChannelRequests target_0201ac1c
#define ClearChannelRequests target_0201acb0
#define UpdateChildStates target_0201ace4
#define SetChannelSlotEntry target_0201ae58
#define ResetChannelSlotArray target_0201aef4
#define RemoveMarkedChannelEntries target_0201af2c
#define MarkChannelEntries target_0201b098
#define InitChannelRecords target_0201b32c
#define DecrementChannelTimers target_0201b520
#define ServiceSendQueue target_0201b56c
#define ClearChannelRecordsForBoth target_0201ba70
#define EnqueueChannelRecordsForMask target_0201bac4
#define UpdateChannelRecordQueue_0201bb20 target_0201bb20
#define QueueOpenChannelRecord target_0201bbc4
#define ReleaseChannelEntriesById target_0201c168
#define ClearAllChannelEntries target_0201c3c8
#define CompleteChannelRequest target_0201c3f8
#define ProcessSendResults target_0201c4c0
#define ReleaseChannelSlot target_0201c6ac
#define ProcessChannelOwnerClose target_0201cce4
#define CloseChannelSlot target_0201cd90
#define MarkChannelActiveBits target_0201cfc8
#define DrainReceivedPackets target_0201d3a0
#define Wireless_CompleteChannelRequestWithCopy target_0201fdf4
#define HwDivide64ThenConvert target_0208f6d8
#define DC_FlushRange target_02093e28
#define MemFill32_0209561c target_0209561c
#define MemCopyAsm target_020956d8
#define MATH_MakeFFTSinTable target_020a63b4
#define MATH_FFT target_020a6680
#define MemCopyBytes target_020a8c44
#define ConstructArrayElements target_020b5f70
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
extern s32 GetUtf8SequenceLength();
extern s32 GetTextMaxLineWidth();
extern s32 ReadMicSamples();
extern s32 GetIndexedBlockAddress();
extern s32 IsBlockReadComplete();
extern s32 GetPendingByteCount();
extern s32 DestructBlockBase_02019878();
extern s32 GetPoolElement();
extern s32 GetEncodedRecordSize();
extern s32 ComputeChannelMask();
extern s32 IsWirelessPeerIdle();
extern s32 HasPendingChannelRequests();
extern s32 AllocChannelBufferAligned();
extern s32 ReturnZero_02093934();
extern s32 DisableIrq();
extern s32 SetIrqDisableBit();
extern s32 GetSharedMicWord();
extern s32 WM_SetMPDataToPortEx();
extern s32 Abs_020a7c48();
extern s32 target_020b3d50();
extern u16 ByteSwap16();
extern u16 GetChannelSlotValue();
extern u16 GetReceiveBufferSize();
extern u16 GetSendBufferSize();
extern u32 CopyBoundedBytes();
extern u32 ClampBlockSizeA();
extern u32 ClampBlockSizeB();
extern u32 GetEncodeChunkSize();
extern u32 GetDecodeChunkSize();
extern u32 GetActiveChannelMask_0201996c();
extern u32 AppendRecordBytes();
extern u32 FX_Sqrt();
extern u8 * GetRingBufferEntry();
extern u8 EstimateMode();
extern u8 target_020b757c[];
extern u8 target_020ba9c0[];
extern u8 target_020c090c[];
extern u8 target_020c090e[];
extern u8 target_020c0910[];
extern u8 target_020c0912[];
extern u8 target_020c0914[];
extern u8 target_020c091c[];
extern u8 target_020c0924[];
extern u8 target_020c0928[];
extern u8 target_020c09b8[];
extern u8 target_020c94f4[];
extern u8 target_021a2b34[];
extern void * CopyChannelRecord();
extern void * ConstructChannelObject();
extern void * ConstructChannel();
extern void * SelectNextItem();
extern void AllocWithFlags();
extern void MeasureMessageGlyph();
extern void ResetScrollState();
extern void TickTicker();
extern void DrawOrientedText();
extern void FreeSampleBuffer();
extern void SetMicSamplingRate();
extern void InvalidateAndCopySamples();
extern void ResetPitchDetector();
extern void DetectPitch();
extern void AdvanceSampleRingBuffer();
extern void PushRingBufferByte();
extern void MemCopyWrapper();
extern void ResetChannelRequest();
extern void SetChannelSlotMode();
extern void SetChannelStateActive();
extern void ClampChannelLength();
extern void SetBlockSizeClamped();
extern void SetRecordBlockField30();
extern void ReleaseChannelSlotByPointer();
extern void ReleaseAllChannelSlots();
extern void target_02019f64();
extern void ResetChannelSlots();
extern void PackNibbleIntoHalfword();
extern void PackByteIntoHalfword();
extern void StoreSwappedHalfword();
extern void ClearFields0CTo14();
extern void AllocateAlignedBuffers();
extern void FreeChannelBuffers_0201a950();
extern void FreeChannelPtrIfSet_0201a9a0();
extern void FreeChannelPtrIfSet_0201a9c4();
extern void ResetSlotQueue();
extern void ClearChannelSlots();
extern void InitChannelRequests();
extern void FreeChannelBuffers_0201ac50();
extern void ClearChannelRequests();
extern void UpdateChildStates();
extern void SetChannelSlotEntry();
extern void ResetChannelSlotArray();
extern void RemoveMarkedChannelEntries();
extern void MarkChannelEntries();
extern void InitChannelRecords();
extern void DecrementChannelTimers();
extern void ServiceSendQueue();
extern void ClearChannelRecordsForBoth();
extern void EnqueueChannelRecordsForMask();
extern void UpdateChannelRecordQueue_0201bb20();
extern void QueueOpenChannelRecord();
extern void ReleaseChannelEntriesById();
extern void ClearAllChannelEntries();
extern void CompleteChannelRequest();
extern void ProcessSendResults();
extern void ReleaseChannelSlot();
extern void ProcessChannelOwnerClose();
extern void CloseChannelSlot();
extern void MarkChannelActiveBits();
extern void DrainReceivedPackets();
extern void CallChannelFreeCallback();
extern void Wireless_CompleteChannelRequestWithCopy();
extern void HwDivide64ThenConvert();
extern void DC_FlushRange();
extern void MemFill32_0209561c();
extern void MemCopyAsm();
extern void MATH_MakeFFTSinTable();
extern void MATH_FFT();
extern void MemCopyBytes();
extern void ConstructArrayElements();

void ResetChannelManagerSlots(undefined *arg0)

{
  ResetChannelSlots(arg0);
  ReleaseAllChannelSlots(arg0);
  ReleaseChannelSlotByPointer(arg0,arg0 + 0x8f4);
  ReleaseChannelSlotByPointer(arg0,arg0 + 0x944);
  u32 *global = (*(u32 * *)target_021a2b34);
  if (*(int *)(arg0 + 0x1620) != 0) {
    CallChannelFreeCallback(global,*(int *)(arg0 + 0x1620));
    *(undefined4 *)(arg0 + 0x1620) = 0;
  }
  *(undefined4 *)(arg0 + 0x1624) = 0;
  *(undefined4 *)(arg0 + 0x1628) = 0;
  FreeChannelBuffers_0201ac50(arg0);
  FreeChannelBuffers_0201a950(arg0);
  return;
}
