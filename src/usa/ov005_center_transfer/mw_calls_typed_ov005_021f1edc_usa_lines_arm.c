/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransferSetSlotEnabledState ov005_021f1edc_usa_lines
#define SetTransferSlotEnabled target_0220185c
#define DrawTransferMessageText target_021e452c
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
extern void DrawTransferMessageText();
extern void SetTransferSlotEnabled();

void TransferSetSlotEnabledState(undefined *arg0)

{
  if (*(int *)(arg0 + 0x25e0) == 0) {
    SetTransferSlotEnabled((int)arg0,0x15,1,0);
  }
  if (*(int *)(arg0 + 0x25e0) < 1) {
    *(int *)(arg0 + 0x25e0) = *(int *)(arg0 + 0x25e0) + 1;
  }
  if (*(int *)(arg0 + 0x25e0) == 1) {
    SetTransferSlotEnabled((int)arg0,0x14,0,1);
    SetTransferSlotEnabled((int)arg0,0x16,1,0);
    DrawTransferMessageText(arg0,0x7009d,0x7009c);
  }
  arg0[0x264c] = arg0[0x264c] & ~0x80u;
  return;
}

