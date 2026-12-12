/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveChannelEntryAt main_0201b0d4_usa_ghidra
/* NAMES END */
typedef unsigned int u32;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;

void RemoveChannelEntryAt(undefined *arg0,uint arg1)

{
  if (*(int *)(arg0 + 0x1a8) == 0) {
    return;
  }
  for (; arg1 < *(int *)(arg0 + 0x1a8) - 1U; arg1 = arg1 + 1) {
    *(undefined4 *)(arg0 + arg1 * 0xc + 0x28) = *(undefined4 *)(arg0 + arg1 * 0xc + 0x34);
    arg0[arg1 * 0xc + 0x2c] = arg0[arg1 * 0xc + 0x38];
    arg0[arg1 * 0xc + 0x2d] = arg0[arg1 * 0xc + 0x39];
    arg0[arg1 * 0xc + 0x2e] = arg0[arg1 * 0xc + 0x3a];
    arg0[arg1 * 0xc + 0x2f] = arg0[arg1 * 0xc + 0x3b];
    *(undefined4 *)(arg0 + arg1 * 0xc + 0x30) = *(undefined4 *)(arg0 + arg1 * 0xc + 0x3c);
  }
  *(uint *)(arg0 + 0x1a8) = *(int *)(arg0 + 0x1a8) - 1U;
  return;
}

