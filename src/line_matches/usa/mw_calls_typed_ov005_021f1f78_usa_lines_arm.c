/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnableTransferSlotAndRefresh ov005_021f1f78_usa_lines
#define SetTransferSlotEnabled target_0220185c
#define DrawTransferMessageText target_021e452c
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
extern void DrawTransferMessageText();
extern void SetTransferSlotEnabled();

void EnableTransferSlotAndRefresh(undefined *arg0)

{
  if (*(int *)(arg0 + 0x25e0) == 1) {
    SetTransferSlotEnabled((int)arg0,0x14,1,0);
    SetTransferSlotEnabled((int)arg0,0x15,0,1);
    SetTransferSlotEnabled((int)arg0,0xf,1,0);
  }
  if (0 < *(int *)(arg0 + 0x25e0)) {
    *(int *)(arg0 + 0x25e0) = *(int *)(arg0 + 0x25e0) + -1;
  }
  DrawTransferMessageText(arg0,0x7009d,0x7009b);
  arg0[0x264c] = arg0[0x264c] & ~0x80u;
  return;
}

