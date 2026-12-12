/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RetryCardOperation main_020076b4_usa_condition
#define AcquireDeviceLock target_02007780
#define UnlockCartridge target_02092b9c
#define RetryCardCommandB5 target_020038a0
#define GetCardStatus_02003acc target_02003acc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;

extern s32 RetryCardCommandB5();
extern s32 GetCardStatus_02003acc();
extern void AcquireDeviceLock();
extern void UnlockCartridge();

int RetryCardOperation(undefined *arg0)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  for (iVar2 = 0; iVar2 < 0x10; iVar2 = iVar2 + 1) {
    AcquireDeviceLock(arg0);
    iVar1 = GetCardStatus_02003acc();
    UnlockCartridge(*(uint *)(arg0 + 0x10cc) & 0xffff);
    if (iVar1 == 0) break;
    AcquireDeviceLock(arg0);
    RetryCardCommandB5();
    UnlockCartridge(*(uint *)(arg0 + 0x10cc) & 0xffff);
  }
  {
      int choice;
      switch (iVar1) {
      default:
          choice = 0;
          break;
      case 0:
          choice = 1;
          break;
      }
      return choice;
  }
}
