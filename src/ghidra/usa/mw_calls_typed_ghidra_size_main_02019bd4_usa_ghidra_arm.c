/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseAllChannelSlots main_02019bd4_usa_ghidra
#define ReleaseChannelSlot target_0201c6ac
/* NAMES END */
typedef unsigned int u32;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
extern void ReleaseChannelSlot();

void ReleaseAllChannelSlots(undefined *arg0)

{
  undefined *puVar1;
  uint arg1;
  
  arg1 = 0;
  do {
    puVar1 = *(undefined **)(arg0 + arg1 * 4 + 0x15e0);
    if ((puVar1 != (undefined *)0x0 && puVar1 != arg0 + 0x8f4) && puVar1 != arg0 + 0x944) {
      ReleaseChannelSlot(arg0,arg1,0);
    }
    arg1 = arg1 + 1;
  } while (arg1 < 0x10);
  return;
}

