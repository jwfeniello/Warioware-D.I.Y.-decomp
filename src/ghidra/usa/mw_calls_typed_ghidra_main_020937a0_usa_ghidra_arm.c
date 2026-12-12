/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitThenHaltLoop main_020937a0_usa_ghidra
#define EnableIrq target_02094b58
#define OS_Halt target_02094ed0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef int bool;
#define true 1
extern s32 EnableIrq();
extern s32 OS_Halt();

int InitThenHaltLoop(void)

{
  EnableIrq();
  do {
    OS_Halt();
  } while( true );
}

