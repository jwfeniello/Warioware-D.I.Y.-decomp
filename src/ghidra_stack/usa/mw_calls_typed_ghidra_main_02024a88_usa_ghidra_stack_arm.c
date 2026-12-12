/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendPacketAndRecordResult main_02024a88_usa_ghidra_stack
#define NetworkSendPacket target_02024a1c
#define MemClearWrapper target_02020b8c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern s32 NetworkSendPacket();
extern s32 target_022456c8();
extern void MemClearWrapper();

int SendPacketAndRecordResult(undefined *arg0,undefined *arg1,undefined *arg2)

{
  int iVar1;
  
  if (*arg0 == '\0') {
    MemClearWrapper(0x1804);
  }
  if (arg2 == (undefined *)0x0 || arg1 == (undefined *)0x0) {
    return 0;
  }
  iVar1 = NetworkSendPacket(arg0,arg2);
  if (iVar1 == 0) {
    return 0;
  }
  target_022456c8(arg1,*(undefined4 *)arg2,*(undefined4 *)(arg2 + 4));
  return 1;
}

