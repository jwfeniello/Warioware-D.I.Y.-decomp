/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemClear target_020b68d0
#define SwapWords_02001c0c target_02001c0c
#define SwapWords_02001c20 target_02001c20
#define IteratorNotEqual_020017cc target_020017cc
#define InitializeReverseEnd target_020017e4
#define InitializeReverseCursor target_02001840
#define AllocPointerVectorStorage target_02001e14
#define MemMove target_020a8c64
#define DecrementIterator target_0200180c
#define PopVectorBack_02001820 target_02001820
#define DestroyVectorStorage_02001dd4 target_02001dd4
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
typedef signed char schar;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code(...);
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define LZCOUNT(x) __clz((u32)(x))
#define SUB84(a,n) ((u32)((u64)(a)>>(8*(n))))
#define CONCAT31(a,b) (((u32)(a)<<8)|(u8)(b))
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
struct DispatchSlot1 {
    virtual void method_0();
    virtual int method_1(...);
};
extern "C" s32 * SwapWords_02001c0c(...);
extern "C" s32 * SwapWords_02001c20(...);
extern "C" s32 IteratorNotEqual_020017cc(...);
extern "C" s32 InitializeReverseEnd(...);
extern "C" s32 InitializeReverseCursor(...);
extern "C" s32 AllocPointerVectorStorage(...);
extern "C" s32 MemMove(...);
extern "C" s32 MemClear(...);
extern "C" u32 DecrementIterator(...);
extern "C" u32 PopVectorBack_02001820(...);
extern "C" void * DestroyVectorStorage_02001dd4(...);

extern "C" void main_02001a88_usa_cppvirtual(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint arg1;
  int *piVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined1 uStack_48;
  undefined1 uStack_47;
  undefined1 auStack_46 [2];
  undefined1 auStack_44 [8];
  undefined1 auStack_3c [8];
  undefined1 auStack_34 [8];
  int iStack_2c;
  int aiStack_28 [3];
  
  aiStack_28[2] = param_4;
  InitializeReverseEnd((int)auStack_34,param_1 + 4);
  while( true ) {
    InitializeReverseCursor((int)auStack_44,(undefined4 *)(param_1 + 4));
    iVar3 = IteratorNotEqual_020017cc(auStack_34,auStack_44);
    if (iVar3 == 0) break;
    piVar2 = (int *)DecrementIterator((uint)auStack_34);
    if ((int *)*piVar2 != (int *)0x0) {
      ((DispatchSlot1 *)(*piVar2))->method_1();
    }
    PopVectorBack_02001820((uint)auStack_3c,(uint)auStack_34);
  }
  iVar3 = *(int *)(param_1 + 8);
  MemClear(auStack_46,1);
  *(int *)(param_1 + 8) = *(int *)(param_1 + 8) - iVar3;
  iStack_2c = 0;
  aiStack_28[0] = 0;
  aiStack_28[1] = 0;
  puVar4 = *(undefined1 **)(param_1 + 4);
  iVar3 = *(int *)(param_1 + 8) * 4;
  uVar1 = iVar3 >> 1;
  arg1 = (int)(iVar3 + (uVar1 >> 0x1e)) >> 2;
  if (arg1 != 0) {
    MemClear(&uStack_47,1);
    AllocPointerVectorStorage(&iStack_2c,arg1);
    MemClear(&uStack_48,1);
    MemMove((undefined1 *)(iStack_2c + aiStack_28[0] * 4),puVar4,
                  ((int)(iVar3 + (uVar1 >> 0x1e)) >> 2) << 2);
    aiStack_28[0] = aiStack_28[0] + ((int)(iVar3 + (uVar1 >> 0x1e)) >> 2);
  }
  SwapWords_02001c0c(aiStack_28 + 1,(int *)(param_1 + 0xc));
  SwapWords_02001c20(&iStack_2c,(int *)(param_1 + 4));
  SwapWords_02001c0c(aiStack_28,(int *)(param_1 + 8));
  DestroyVectorStorage_02001dd4(&iStack_2c);
  return;
}

