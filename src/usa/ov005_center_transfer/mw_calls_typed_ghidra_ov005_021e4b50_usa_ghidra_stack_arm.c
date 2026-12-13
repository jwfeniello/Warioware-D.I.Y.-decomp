/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferPanelMode ov005_021e4b50_usa_ghidra_stack
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SetTransferDialogText target_021fc71c
#define RefreshTransferPanelEntrySprites target_02201b00
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

typedef int bool;
typedef unsigned char undefined;
extern s8 * GetMessageString();
extern u8 gMessageBank[];
extern u8 target_02206150[];
extern void SetTransferDialogText();
extern void RefreshTransferPanelEntrySprites();

void SetTransferPanelMode(undefined *arg0,undefined *arg1,int arg2,int arg3)

{
  undefined *arg1_00;
  
  if (*(int *)(arg0 + 0x25e4) == arg2) {
    return;
  }
  *(int *)(arg0 + 0x25e4) = arg2;
  RefreshTransferPanelEntrySprites(arg0,arg1,(*(s32 *)target_02206150),(*(s32 *)(target_02206150+0x4)));
  arg1_00 = GetMessageString((undefined *)((u32)gMessageBank),arg3);
  SetTransferDialogText(arg0,arg1_00,0);
  return;
}

