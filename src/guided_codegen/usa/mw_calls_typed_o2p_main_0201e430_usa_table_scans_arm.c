/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetLastChannelState main_0201e430_usa_table_scans
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;

int GetLastChannelState(undefined *arg0)

{
  int iVar1;
  int iVar2;
  int iVar3;

  iVar3 = 0;
  iVar2 = *(int *)(arg0 + 0x2378);
  for (iVar3 = 0; iVar3 < 16; iVar3++) {
    int entry = *(int *)(arg0 + iVar3 * 4 + 0x237c);
    if (entry == 11)
      break;
    iVar2 = entry;
  }
  return iVar2;
}
