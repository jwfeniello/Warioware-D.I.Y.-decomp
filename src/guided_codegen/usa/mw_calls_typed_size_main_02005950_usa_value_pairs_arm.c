/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTouchHistoryEntry main_02005950_usa_value_pairs
#define IteratorNotEqual_020017cc target_020017cc
#define SendCardCommandWaitReady target_02002c04
#define SendCardCommandWaitIdle target_02002c48
#define WriteCardCommand target_02002c8c
#define WriteCardPages target_02002efc
#define WaitCardReadStatus target_02003274
#define PollCardTransfer target_02003314
#define PollOrStartCardRead target_020033c8
#define CheckCardTransferWithError target_02003418
#define PollCardTransferStep target_02003474
#define RetryCardOperation target_020076b4
#define AllocNextFreeSlot target_0208dce0
#define IsIdle target_0208dea0
#define PlaySoundById target_0208e930
#define FS_OpenFile target_02098d78
#define FileResetSeekState target_02098dc0
#define GetTouchStateField10 target_0209ad28
#define Abs_020a7c48 target_020a7c48
#define CardReadStatusByte target_02003068
#define DecrementIterator target_0200180c
#define ConstructResourceHandle target_0200138c
#define GetVectorEnd target_0200147c
#define InitializeReverseEnd target_020017e4
#define PopVectorBack_02001820 target_02001820
#define InitializeReverseCursor target_02001840
#define CreateChildSceneObject target_02002620
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define EnqueueDmaRequest target_02002b8c
#define SendCardCommand82 target_02003054
#define SendCardCommand85 target_020030a0
#define SendCardCommand8B target_020030b4
#define SendCardReadCommand target_020030c8
#define SendCardCommand84 target_020030e8
#define SendCardCommandB5 target_020030fc
#define CopyHalfwordQuad target_02004fdc
#define WrapByteRange target_02005000
#define AlignSoundBuffer target_02005ca0
#define ProcessSoundUpdateLocked target_0208bf3c
#define ClearWord target_0208c33c
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndHeapLoadState target_0208dd2c
#define GX_SetGraphicsMode target_0208fdc8
#define SetSubBgMode target_0208fe30
#define G2x_SetBGyAffine_ target_02091324
#define DC_FlushRange target_02093e28
#define MI_DmaFill32 target_02094eec
#define MI_DmaCopy32 target_02094f6c
#define MI_DmaFill16 target_02094fdc
#define MI_DmaCopy16 target_0209505c
#define MI_StopDma target_0209528c
#define DmaFillWords32 target_02095408
#define DmaFillHalfwords16 target_02095468
#define InitFileHandle target_02098a98
#define FileRead target_02098f14
#define TP_GetCalibratedPoint target_0209af24
#define MemMove target_020a8c64
#define MemClear target_020b68d0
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
extern int IteratorNotEqual_020017cc();
extern int SendCardCommandWaitReady();
extern int SendCardCommandWaitIdle();
extern int WriteCardCommand();
extern int WriteCardPages();
extern int WaitCardReadStatus();
extern int PollCardTransfer();
extern int PollOrStartCardRead();
extern int CheckCardTransferWithError();
extern int PollCardTransferStep();
extern int RetryCardOperation();
extern int AllocNextFreeSlot();
extern int IsIdle();
extern int PlaySoundById();
extern int FS_OpenFile();
extern int FileResetSeekState();
extern int GetTouchStateField10();
extern int Abs_020a7c48();
extern u8 target_020b7500[];
extern u8 target_020bfdd0[];
extern u8 target_020c94a8[];
extern u8 target_0219f010[];
extern u8 target_0219f920[];
extern u8 target_021a2b3c[];
extern u8 target_027e0000[];
extern unsigned char CardReadStatusByte();
extern unsigned short * target_02005950();
extern void *** DecrementIterator();
extern void ConstructResourceHandle();
extern void GetVectorEnd();
extern void InitializeReverseEnd();
extern void PopVectorBack_02001820();
extern void InitializeReverseCursor();
extern void CreateChildSceneObject();
extern void AllocWithFlags();
extern void FreeHeapLocked();
extern void EnqueueDmaRequest();
extern void SendCardCommand82();
extern void SendCardCommand85();
extern void SendCardCommand8B();
extern void SendCardReadCommand();
extern void SendCardCommand84();
extern void SendCardCommandB5();
extern void CopyHalfwordQuad();
extern void WrapByteRange();
extern void AlignSoundBuffer();
extern void ProcessSoundUpdateLocked();
extern void ClearWord();
extern void NNS_SndPlayerSetVolume();
extern void NNS_SndHeapLoadState();
extern void GX_SetGraphicsMode();
extern void SetSubBgMode();
extern void G2x_SetBGyAffine_();
extern void DC_FlushRange();
extern void MI_DmaFill32();
extern void MI_DmaCopy32();
extern void MI_DmaFill16();
extern void MI_DmaCopy16();
extern void MI_StopDma();
extern void DmaFillWords32();
extern void DmaFillHalfwords16();
extern void InitFileHandle();
extern void FileRead();
extern void TP_GetCalibratedPoint();
extern void MemMove();
extern void MemClear();

unsigned short * GetTouchHistoryEntry(void *a1, int a2)
{
  int v2; 
  int v3; 
  int i; 

  if ( *((u32 *)a1 + 517) == 1 && (v2 = *((u32 *)a1 + 519)) != 0 )
  {
    v3 = *((u32 *)a1 + 520) - a2;
    if (v3 >= 0) return (unsigned short *)(v2 + 8 * v3);
    return (unsigned short *)target_020b7500;
  }
  else
  {
    for ( i = *(u32 *)a1 - a2; i < 0; i += 256 )
      ;
    while ( i >= 256 )
      i -= 256;
    return (unsigned short *)(((char *)a1 + 8) + 8 * i);
  }
}
