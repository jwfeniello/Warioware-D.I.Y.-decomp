/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NetworkSendPacket main_02024a1c_usa_ghidra_stack
#define MemClearWrapper target_02020b8c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern s32 target_02245088();
extern void MemClearWrapper();

int NetworkSendPacket(undefined *arg0,undefined *arg1)

{
  int iVar1;
  
  if (*arg0 == '\0') {
    MemClearWrapper(0x17d1);
  }
  if (*(int *)(arg0 + 0x31c0) == 0) {
    MemClearWrapper(0x17d2);
  }
  if (arg1 == (undefined *)0x0) {
    return 0;
  }
  iVar1 = target_02245088(*(undefined4 *)(arg0 + 0x31c0),*(undefined4 *)arg1,
                          *(undefined4 *)(arg1 + 4));
  return (uint)(iVar1 != 0);
}

