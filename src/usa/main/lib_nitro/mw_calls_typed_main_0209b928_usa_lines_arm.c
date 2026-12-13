/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendPxiCommandLocked main_0209b928_usa_lines
#define SetIrqDisableBit target_02094b80
#define SendPxiCommandRetry target_0209bce4
#define DisableIrq target_02094b6c
#define TryAcquireBusyFlag target_0209b568
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned int undefined4;
extern s32 DisableIrq();
extern s32 SetIrqDisableBit();
extern s32 TryAcquireBusyFlag();
extern s32 SendPxiCommandRetry();
extern u8 target_021d66cc[];

int SendPxiCommandLocked(int arg0, int arg1, int arg2, int arg3, undefined4 slot_4)

{
  int arg0_00;
  int iVar1;

  
  arg0_00 = DisableIrq();
  iVar1 = TryAcquireBusyFlag();
  if (iVar1 == 0) {
    SetIrqDisableBit(arg0_00);
    return 1;
  }
  (*(s32 *)(target_021d66cc+0x20)) = arg3;
  (*(u32 *)(target_021d66cc+0x24)) = slot_4;
  (*(s32 *)(target_021d66cc+0x28)) = arg2;
  SendPxiCommandRetry(arg0 & 0xffU | 0x2006100);
  SendPxiCommandRetry(arg1 & 0xffffU | 0x1010000);
  SetIrqDisableBit(arg0_00);
  return 0;
}

