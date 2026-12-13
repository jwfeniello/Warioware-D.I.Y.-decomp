/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunWithHandlerAndGetResult main_0209b9ac_usa_ghidra_infer
#define StoreIfNonNullAndReturn target_0209b674
#define SendPxiCommandLocked target_0209b928
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
typedef unsigned int undefined4;
extern s32 StoreIfNonNullAndReturn();
extern s32 SendPxiCommandLocked();
extern u8 target_020c7fb4[];

int RunWithHandlerAndGetResult(int param_1,int param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  int iStack_c;
  undefined4 uStack_8;
  
  uStack_8 = param_4;
  iVar1 = SendPxiCommandLocked(param_1,param_2,param_3,((u32)StoreIfNonNullAndReturn),(uint)&iStack_c);
  if (iVar1 == 0) {
    (*(*(s32 (**)())target_020c7fb4))();
    return iStack_c;
  }
  return iVar1;
}

