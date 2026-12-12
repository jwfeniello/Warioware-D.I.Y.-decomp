/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTransferEntryRecent ov005_021efa98_usa_ghidra_infer
#define DaysBetweenTransferDates target_021de5a8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned int undefined4;
extern s32 DaysBetweenTransferDates();
extern u8 target_021a2b90[];

bool IsTransferEntryRecent(undefined4 param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  
  iVar1 = DaysBetweenTransferDates(param_2,param_3,param_4,*(int *)((*(s32 *)target_021a2b90) + 0x754) + 2000,
                              *(int *)((*(s32 *)target_021a2b90) + 0x758),*(int *)((*(s32 *)target_021a2b90) + 0x75c));
  return iVar1 < 7;
}

