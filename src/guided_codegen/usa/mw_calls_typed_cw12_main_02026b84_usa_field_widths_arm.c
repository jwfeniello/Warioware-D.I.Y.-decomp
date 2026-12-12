/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleLidStateChange main_02026b84_usa_field_widths
#define RetryCardOperation target_020076b4
#define FsSyncCall_ba88 target_0209bb10
#define PM_GetBackLight target_0209bc84
#define PM_SetLCDPower target_0209c234
#define gBackupDevice target_0219f920
#define ForwardLidCall_02006238 target_02006238
#define DisableDisplayCaptureMode target_0208fd44
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned char byte;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
extern s32 RetryCardOperation();
extern s32 FsSyncCall_ba88();
extern s32 PM_GetBackLight();
extern s32 PM_SetLCDPower();
extern u8 target_020ca010[];
extern u8 gBackupDevice[];
extern u8 target_04001000[];
extern void ForwardLidCall_02006238();
extern void DisableDisplayCaptureMode();

int HandleLidStateChange(int arg0)

{
  int iVar1;
  uint uVar2;
  int iStack_10;
  int iStack_c;
  
  RetryCardOperation((undefined *)((u32)gBackupDevice));
  if (((u32)*(u8 *)(arg0 + 5) << 25) >> 31 != 0) {
    ForwardLidCall_02006238(((u32)target_020ca010),1);
  }
  iVar1 = PM_GetBackLight((int)&iStack_c,(int)&iStack_10);
  if (iVar1 == 0) {
    *(u8 *)(arg0 + 6) = iStack_c == 1;
    *(u8 *)(arg0 + 7) = iStack_10 == 1;
    FsSyncCall_ba88(2,0);
  }
  else {
    *(undefined1 *)(arg0 + 6) = 0;
    *(undefined1 *)(arg0 + 7) = 0;
  }
  DisableDisplayCaptureMode();
  (*(u32 *)target_04001000) = (*(u32 *)target_04001000) & 0xfffeffff;
  if (((u32)*(u8 *)(arg0 + 5) << 28) >> 31 != 0) {
    PM_SetLCDPower(0);
    *(byte *)(arg0 + 5) = *(byte *)(arg0 + 5) | 0x10;
  }
  *(undefined1 *)(arg0 + 4) = 1;
  uVar2 = *(byte *)(arg0 + 5) & 0xfffffffe;
  *(char *)(arg0 + 5) = (char)uVar2;
  return uVar2;
}
