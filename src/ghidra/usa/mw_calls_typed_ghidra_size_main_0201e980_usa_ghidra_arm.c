/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearChannelPeerEntries main_0201e980_usa_ghidra
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined1;

void ClearChannelPeerEntries(int arg0)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    *(undefined1 *)(arg0 + 0x17ca + iVar2 * 0x23) = 0;
    iVar1 = arg0 + 0x17ca + iVar2 * 0x23;
    *(undefined1 *)(iVar1 + 1) = 0;
    *(undefined1 *)(iVar1 + 0x20) = 0;
    *(undefined1 *)(iVar1 + 0x21) = 0;
    iVar2 = iVar2 + 1;
    *(undefined1 *)(iVar1 + 0x22) = 0;
  } while (iVar2 < 0x10);
  return;
}

