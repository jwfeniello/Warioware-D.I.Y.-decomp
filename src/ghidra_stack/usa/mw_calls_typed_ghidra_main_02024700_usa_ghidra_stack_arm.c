/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MarkSlotPending main_02024700_usa_ghidra_stack
#define MemClearWrapper target_02020b8c
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
extern void MemClearWrapper();

void MarkSlotPending(undefined *arg0, int slot_1)

{

  
  if (slot_1 == 0) {
    MemClearWrapper(0x16ef);
  }
  *(undefined1 *)(slot_1 + 2) = 1;
  *(undefined1 *)(slot_1 + 3) = 1;
  return;
}

