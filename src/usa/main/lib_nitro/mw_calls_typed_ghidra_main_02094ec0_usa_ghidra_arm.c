/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HaltForever main_02094ec0_usa_ghidra
#define DisableIrq target_02094b6c
#define OS_Halt target_02094ed0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef int bool;
#define true 1
extern s32 DisableIrq();
extern s32 OS_Halt();

int HaltForever(void)

{
  do {
    DisableIrq();
    OS_Halt();
  } while( true );
}

