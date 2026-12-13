/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemClear target_020b68d0
#define SwapWords_02001c0c target_02001c0c
#define SwapWords_02001c20 target_02001c20
#define IteratorNotEqual_020017cc target_020017cc
#define GetVectorReverseBegin target_020017e4
#define MakeReverseIterator target_02001840
#define AllocPointerVectorStorage target_02001e14
#define MemMove target_020a8c64
#define DereferenceReverseIterator target_0200180c
#define PostIncrementReverseIterator target_02001820
#define DestroyVectorStorage_02001dd4 target_02001dd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef unsigned int uint;
typedef unsigned char undefined1;
typedef unsigned int undefined4;
struct DispatchSlot1 {
    virtual void method_0();
    virtual int method_1(...);
};
extern "C" s32 * SwapWords_02001c0c(...);
extern "C" s32 * SwapWords_02001c20(...);
extern "C" s32 IteratorNotEqual_020017cc(...);
extern "C" s32 GetVectorReverseBegin(...);
extern "C" s32 MakeReverseIterator(...);
extern "C" s32 AllocPointerVectorStorage(...);
extern "C" s32 MemMove(...);
extern "C" s32 MemClear(...);
extern "C" u32 DereferenceReverseIterator(...);
extern "C" u32 PostIncrementReverseIterator(...);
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
  GetVectorReverseBegin((int)auStack_34,param_1 + 4);
  while( true ) {
    MakeReverseIterator((int)auStack_44,(undefined4 *)(param_1 + 4));
    iVar3 = IteratorNotEqual_020017cc(auStack_34,auStack_44);
    if (iVar3 == 0) break;
    piVar2 = (int *)DereferenceReverseIterator((uint)auStack_34);
    if ((int *)*piVar2 != (int *)0x0) {
      ((DispatchSlot1 *)(*piVar2))->method_1();
    }
    PostIncrementReverseIterator((uint)auStack_3c,(uint)auStack_34);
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

