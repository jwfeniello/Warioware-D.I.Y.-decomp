/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CreateChildSceneObject main_02002620_usa_object_state
#define IteratorNotEqual_020017cc target_020017cc
#define RetryCardOperation target_020076b4
#define RunSceneLoop target_02027d34
#define ShutdownGameSystems target_02027ed0
#define GX_VBlankIntr target_0208fd10
#define EnableIrqMask target_0209281c
#define OS_InitTick target_02094564
#define OS_InitAlarm target_02094790
#define OS_WaitVBlankIntr target_02094be8
#define FS_OpenFile target_02098d78
#define FileResetSeekState target_02098dc0
#define TP_Init target_0209a95c
#define CARD_SetThreadPriority target_0209d428
#define DestructAndReturnSelf_020a8cb0 target_020a8cb0
#define Printf target_020aaedc
#define RuntimeU32Div target_020b4174
#define GetPointerVectorCapacity target_02001d1c
#define AllocPointerArrayOrPanic target_02001e74
#define DestroyVectorStorage_02001dd4 target_02001dd4
#define InitVectorNode_02001e58 target_02001e58
#define DecrementIterator target_0200180c
#define InitializeBackgrounds target_02000ef0
#define SetDtcmFlagAndCall target_02001114
#define SetDtcmFlag2000 target_02001140
#define ConstructResourceHandle target_0200138c
#define GetVectorEnd target_0200147c
#define ErasePointerVectorItem target_02001590
#define InitializeReverseEnd target_020017e4
#define PopVectorBack_02001820 target_02001820
#define InitializeReverseCursor target_02001840
#define SwapWords_02001c0c target_02001c0c
#define SwapWords_02001c20 target_02001c20
#define AllocPointerVectorStorage target_02001e14
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define DoNothing_0200283c target_0200283c
#define OperatorDelete_02002878 target_02002878
#define DoNothing_0208fbc0 target_0208fbc0
#define GX_Init target_0208fbc4
#define DisableDisplayCaptureMode target_0208fd44
#define GX_DispOn target_0208fd80
#define GX_SetGraphicsMode target_0208fdc8
#define SetSubBgMode target_0208fe30
#define GX_SetBankForBG target_0208ff8c
#define GX_SetBankForOBJ target_0209021c
#define GX_SetBankForBGExtPltt target_0209036c
#define GX_SetBankForOBJExtPltt target_0209046c
#define GX_SetBankForTex target_02090518
#define GX_SetBankForTexPltt target_020906f0
#define GX_SetBankForLCDC target_020909b8
#define GX_SetBankForSubBG target_020909d8
#define GX_SetBankForSubOBJ target_02090a80
#define GX_SetBankForSubBGExtPltt target_02090af0
#define GX_SetBankForSubOBJExtPltt target_02090b70
#define ClearIrqFlag_021d45a0 target_02090e70
#define G2x_SetBGyAffine_ target_02091324
#define G3X_Init target_020914a4
#define G3X_InitMtxStack target_020915d8
#define SetCaptureControl target_02091670
#define G3X_InitTable target_02091698
#define OS_SetIrqFunction target_0209264c
#define DC_FlushRange target_02093e28
#define MI_StopDma target_0209528c
#define MemFill32 target_02095568
#define InitFileSystemOnce target_02098a70
#define InitFileHandle target_02098a98
#define FileRead target_02098f14
#define InitArenaHeap target_02099220
#define InitPxiSubsystemOnce target_0209c4ac
#define AbortProgram target_020a78d0
#define MemCopyBytes target_020a8c44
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
extern s32 IteratorNotEqual_020017cc();
extern s32 RetryCardOperation();
extern s32 RunSceneLoop();
extern s32 ShutdownGameSystems();
extern s32 GX_VBlankIntr();
extern s32 EnableIrqMask();
extern s32 OS_InitTick();
extern s32 OS_InitAlarm();
extern s32 OS_WaitVBlankIntr();
extern s32 FS_OpenFile();
extern s32 FileResetSeekState();
extern s32 TP_Init();
extern s32 CARD_SetThreadPriority();
extern s32 DestructAndReturnSelf_020a8cb0();
extern s32 Printf();
extern s32 RuntimeU32Div();
extern u32 GetPointerVectorCapacity();
extern u8 target_020bfdd0[];
extern u8 target_020c88a0[];
extern u8 target_0219f920[];
extern u8 target_021a2cd4[];
extern u8 target_027e0021[];
extern u8 target_04000000[];
extern u8 target_04000008[];
extern u8 target_0400000a[];
extern u8 target_0400000c[];
extern u8 target_0400000e[];
extern u8 target_04000010[];
extern u8 target_04000014[];
extern u8 target_04000018[];
extern u8 target_0400001c[];
extern u8 target_04000050[];
extern u8 target_04000060[];
extern u8 target_04000208[];
extern u8 target_04000304[];
extern u8 target_04000540[];
extern u8 target_04001000[];
extern u8 target_04001008[];
extern u8 target_0400100a[];
extern u8 target_0400100c[];
extern u8 target_0400100e[];
extern u8 target_04001010[];
extern u8 target_04001014[];
extern u8 target_04001018[];
extern u8 target_0400101c[];
extern u8 target_04001050[];
extern void * AllocPointerArrayOrPanic();
extern void ** DestroyVectorStorage_02001dd4();
extern void ** InitVectorNode_02001e58();
extern void *** DecrementIterator();
extern void InitializeBackgrounds();
extern void SetDtcmFlagAndCall();
extern void SetDtcmFlag2000();
extern void ConstructResourceHandle();
extern void GetVectorEnd();
extern void ErasePointerVectorItem();
extern void InitializeReverseEnd();
extern void PopVectorBack_02001820();
extern void InitializeReverseCursor();
extern void SwapWords_02001c0c();
extern void SwapWords_02001c20();
extern void AllocPointerVectorStorage();
extern void target_02002620();
extern void AllocWithFlags();
extern void FreeHeapLocked();
extern void DoNothing_0200283c();
extern void OperatorDelete_02002878();
extern void DoNothing_0208fbc0();
extern void GX_Init();
extern void DisableDisplayCaptureMode();
extern void GX_DispOn();
extern void GX_SetGraphicsMode();
extern void SetSubBgMode();
extern void GX_SetBankForBG();
extern void GX_SetBankForOBJ();
extern void GX_SetBankForBGExtPltt();
extern void GX_SetBankForOBJExtPltt();
extern void GX_SetBankForTex();
extern void GX_SetBankForTexPltt();
extern void GX_SetBankForLCDC();
extern void GX_SetBankForSubBG();
extern void GX_SetBankForSubOBJ();
extern void GX_SetBankForSubBGExtPltt();
extern void GX_SetBankForSubOBJExtPltt();
extern void ClearIrqFlag_021d45a0();
extern void G2x_SetBGyAffine_();
extern void G3X_Init();
extern void G3X_InitMtxStack();
extern void SetCaptureControl();
extern void G3X_InitTable();
extern void OS_SetIrqFunction();
extern void DC_FlushRange();
extern void MI_StopDma();
extern void MemFill32();
extern void InitFileSystemOnce();
extern void InitFileHandle();
extern void FileRead();
extern void InitArenaHeap();
extern void InitPxiSubsystemOnce();
extern void AbortProgram();
extern void MemCopyBytes();
extern void MemMove();
extern void MemClear();

void CreateChildSceneObject(undefined *arg0,int arg1)

{
  int iVar1;
  int iVar2;
  
  int obj=*(int *)(arg0+0x28);
  iVar1 = ((int (**)())*(int*)obj)[0](obj,arg1);
  *(int *)(arg0 + 0x24) = iVar1;
  *(undefined **)(iVar1 + 0x10) = arg0;
  *(int *)(*(int *)(arg0 + 0x24) + 0x14) = arg1;
  iVar1 = 0;
  do {
    *(undefined4 *)(*(int *)(arg0 + 0x24) + iVar1 * 4 + 0x18) =
         *(undefined4 *)(arg0 + iVar1 * 4 + 0x7c);
    iVar2 = iVar1 + 1;
    *(undefined4 *)(arg0 + iVar1 * 4 + 0x7c) = 0;
    iVar1 = iVar2;
  } while (iVar2 < 8);
  return;
}
