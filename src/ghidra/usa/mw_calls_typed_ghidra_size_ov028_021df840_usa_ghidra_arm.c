/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetAllListWidgetsEnabled ov028_021df840_usa_ghidra
#define GetEntryAt target_0201168c
#define SetAnimationActive target_0200ee2c
/* NAMES END */
typedef unsigned int u32;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
extern void * GetEntryAt();
extern void SetAnimationActive();

void SetAllListWidgetsEnabled(undefined *arg0,int arg1)

{
  undefined *arg0_00;
  uint arg1_00;
  
  for (arg1_00 = 0; arg1_00 < *(uint *)(arg0 + 0x2834); arg1_00 = arg1_00 + 1) {
    arg0_00 = GetEntryAt(arg0 + 0x2768,arg1_00);
    SetAnimationActive(arg0_00,arg1);
  }
  return;
}

