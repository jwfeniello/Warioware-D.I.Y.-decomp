/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TerminateAndHalt main_0209bbe4_usa_ghidra
#define RunWithSwappedHandler target_0209bb98
#define DisableIrq target_02094b6c
#define SVC_WaitByLoop target_02094bdc
#define OS_Halt target_02094ed0
#define ResetAllDmaChannels target_02095308
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef int bool;
#define true 1
extern s32 DisableIrq();
extern s32 SVC_WaitByLoop();
extern s32 OS_Halt();
extern s32 RunWithSwappedHandler();
extern void ResetAllDmaChannels();

int TerminateAndHalt(void)

{
  int iVar1;
  
  iVar1 = RunWithSwappedHandler();
  while (iVar1 != 0) {
    SVC_WaitByLoop(0xa3a47);
    iVar1 = RunWithSwappedHandler();
  }
  DisableIrq();
  ResetAllDmaChannels();
  do {
    OS_Halt();
  } while( true );
}

