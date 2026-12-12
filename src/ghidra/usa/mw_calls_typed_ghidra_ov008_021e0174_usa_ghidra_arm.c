/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetGlobalTimerD4AndCall ov008_021e0174_usa_ghidra
#define OpenCategorySelectionScreen target_021dfd6c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
extern u8 target_0219f010[];
extern void OpenCategorySelectionScreen();

void SetGlobalTimerD4AndCall(undefined * slot_0)

{

  
  (*(u32 *)(target_0219f010+0xd4)) = 0x1e;
  OpenCategorySelectionScreen(slot_0);
  return;
}

