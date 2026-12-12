/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginNetworkRequest main_02025244_usa_ghidra_stack
#define IsTransferReadyToSend target_02025148
#define BeginPendingOperation target_02025620
#define ClearPendingOperationFlag_02025678 target_02025678
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern s32 IsTransferReadyToSend();
extern s32 target_02216be0();
extern void BeginPendingOperation();
extern void ClearPendingOperationFlag_02025678();

void BeginNetworkRequest(undefined *arg0,int arg1,int arg2,int arg3)

{
  int iVar1;
  
  iVar1 = IsTransferReadyToSend(arg0);
  if ((iVar1 == 0 || arg1 == 0) || arg3 == 0) {
    arg0[0xfc7] = 1;
    return;
  }
  *(int *)(arg0 + 0xfd4) = arg2;
  *(int *)(arg0 + 0xfd8) = arg3;
  arg0[0xfdc] = 0;
  BeginPendingOperation(arg0);
  iVar1 = target_02216be0(arg1,*(undefined4 *)(arg0 + 0xfd4),*(undefined4 *)(arg0 + 0xfd8));
  if (iVar1 == 0) {
    ClearPendingOperationFlag_02025678(arg0);
    return;
  }
  return;
}

