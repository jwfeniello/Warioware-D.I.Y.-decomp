/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartNetworkSendBuffer main_020252b0_usa_ghidra_stack
#define IsTransferReadyToSend target_02025148
#define MemClearWrapper target_02020b8c
#define BeginPendingOperation target_02025620
#define ClearPendingOperationFlag_02025678 target_02025678
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
extern s32 IsTransferReadyToSend();
extern s32 target_02216c28();
extern void MemClearWrapper();
extern void BeginPendingOperation();
extern void ClearPendingOperationFlag_02025678();

void StartNetworkSendBuffer(undefined *arg0,int arg1,int arg2,uint arg3)

{
  int iVar1;
  
  if (arg3 < 0x80) {
    MemClearWrapper(0x1a82);
  }
  iVar1 = IsTransferReadyToSend(arg0);
  if (iVar1 == 0 || arg1 == 0) {
    arg0[0xfc7] = 1;
    return;
  }
  BeginPendingOperation(arg0);
  iVar1 = target_02216c28(arg1,arg2,arg3);
  if (iVar1 == 0) {
    ClearPendingOperationFlag_02025678(arg0);
    return;
  }
  return;
}

