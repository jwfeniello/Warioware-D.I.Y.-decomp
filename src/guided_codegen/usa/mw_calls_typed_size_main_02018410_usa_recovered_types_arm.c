/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMicPitchLevel main_02018410_usa_recovered_types
#define ReadMicSamples target_02017914
#define DetectPitch target_02017ba8
#define AdvanceSampleRingBuffer target_02017e8c
#define GetUtf8SequenceLength target_020011ec
#define GetTextMaxLineWidth target_0200b738
#define GetIndexedBlockAddress target_02018a0c
#define IsBlockReadComplete target_02018ba0
#define GetPendingByteCount target_02018be8
#define DestructBlockBase_02019878 target_02019878
#define GetPoolElement target_0201aa14
#define GetEncodedRecordSize target_0201bebc
#define ReturnZero_02093934 target_02093934
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define GetSharedMicWord target_0209b2dc
#define ByteSwap16 target_02019234
#define CopyBoundedBytes target_02018578
#define ClampBlockSizeB target_02018d64
#define GetEncodeChunkSize target_02018dc0
#define GetDecodeChunkSize target_0201966c
#define GetActiveChannelMask_0201996c target_0201996c
#define AppendRecordBytes target_0201c350
#define FX_Sqrt target_0208f6f8
#define GetRingBufferEntry target_02018080
#define CopyChannelRecord target_020196a0
#define ConstructChannelObject target_020196e4
#define ConstructChannel target_02019710
#define AllocWithFlags target_02002730
#define MeasureMessageGlyph target_0200b7d4
#define TickTicker target_02017370
#define DrawOrientedText target_020175e4
#define FreeSampleBuffer target_02017828
#define SetMicSamplingRate target_02017858
#define InvalidateAndCopySamples target_02017a84
#define ResetPitchDetector target_02017b60
#define MemCopyWrapper target_0201856c
#define ResetChannelRequest target_020186dc
#define SetChannelSlotMode target_02018774
#define SetChannelStateActive target_020187e4
#define ClampChannelLength target_02018934
#define SetBlockSizeClamped target_02018b30
#define SetRecordBlockField30 target_02018c00
#define ClearFields0CTo14 target_0201a85c
#define ResetSlotQueue target_0201a9e8
#define ClearChannelSlots target_0201abac
#define ResetChannelSlotArray target_0201aef4
#define InitChannelRecords target_0201b32c
#define QueueOpenChannelRecord target_0201bbc4
#define ClearAllChannelEntries target_0201c3c8
#define ReleaseChannelSlot target_0201c6ac
#define CloseChannelSlot target_0201cd90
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
extern s32 GetUtf8SequenceLength();
extern s32 GetTextMaxLineWidth();
extern s32 ReadMicSamples();
extern s32 GetIndexedBlockAddress();
extern s32 IsBlockReadComplete();
extern s32 GetPendingByteCount();
extern s32 DestructBlockBase_02019878();
extern s32 GetPoolElement();
extern s32 GetEncodedRecordSize();
extern s32 ReturnZero_02093934();
extern s32 DisableIrq();
extern s32 SetIrqDisableBit();
extern s32 GetSharedMicWord();
extern u16 ByteSwap16();
extern u32 CopyBoundedBytes();
extern u32 ClampBlockSizeB();
extern u32 GetEncodeChunkSize();
extern u32 GetDecodeChunkSize();
extern u32 GetActiveChannelMask_0201996c();
extern u32 AppendRecordBytes();
extern u32 FX_Sqrt();
extern u32 target_020b757c;
extern u32 target_020ba9c2;
extern u32 target_020c09b8;
extern u8 * GetRingBufferEntry();
extern void * CopyChannelRecord();
extern void * ConstructChannelObject();
extern void * ConstructChannel();
extern void AllocWithFlags();
extern void MeasureMessageGlyph();
extern void TickTicker();
extern void DrawOrientedText();
extern void FreeSampleBuffer();
extern void SetMicSamplingRate();
extern void InvalidateAndCopySamples();
extern void ResetPitchDetector();
extern void DetectPitch();
extern void AdvanceSampleRingBuffer();
extern void MemCopyWrapper();
extern void ResetChannelRequest();
extern void SetChannelSlotMode();
extern void SetChannelStateActive();
extern void ClampChannelLength();
extern void SetBlockSizeClamped();
extern void SetRecordBlockField30();
extern void ClearFields0CTo14();
extern void ResetSlotQueue();
extern void ClearChannelSlots();
extern void ResetChannelSlotArray();
extern void InitChannelRecords();
extern void QueueOpenChannelRecord();
extern void ClearAllChannelEntries();
extern void ReleaseChannelSlot();
extern void CloseChannelSlot();
extern void DC_FlushRange();
extern void MemFill32_0209561c();
extern void MemCopyAsm();
extern void MATH_MakeFFTSinTable();
extern void MATH_FFT();
extern void MemCopyBytes();
extern void ConstructArrayElements();

void UpdateMicPitchLevel(undefined *arg0)

{
  uint uVar1;
  undefined1 auStack_208 [512];
  
  *(int *)(arg0 + 0x1030) = *(int *)(arg0 + 0x1030) + 1;
  if ((((struct { unsigned char flag:1; } *)&arg0[0x1034])->flag) != 0) {
    uVar1 = 0;
    if (0x22 < *(int *)(arg0 + 0x1030)) {
      ReadMicSamples(arg0,(int)auStack_208,0x200);
      DetectPitch(arg0 + 0x30,auStack_208);
      uVar1 = *(uint *)(arg0 + 0xfb8);
    }
    if ((int)uVar1 < 0) {
      uVar1 = 0;
    }
    if (0xff < (int)uVar1) {
      uVar1 = 0xff;
    }
    AdvanceSampleRingBuffer(arg0 + 0xfd4,uVar1 & 0xff);
  }
  return;
}
