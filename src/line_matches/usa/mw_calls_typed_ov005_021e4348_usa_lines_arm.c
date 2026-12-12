/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IncrementTransferPageAndEnableSlots ov005_021e4348_usa_lines
#define SetTransferSlotEnabled target_0220185c
#define DrawTransferMessageText target_021e452c
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
extern void DrawTransferMessageText();
extern void SetTransferSlotEnabled();

void IncrementTransferPageAndEnableSlots(undefined *arg0)

{
  if (*(int *)(arg0 + 0x25e0) == 0) {
    SetTransferSlotEnabled((int)arg0,0xe,1,0);
  }
  if (*(int *)(arg0 + 0x25e0) < 1) {
    *(int *)(arg0 + 0x25e0) = *(int *)(arg0 + 0x25e0) + 1;
  }
  if (*(int *)(arg0 + 0x25e0) == 1) {
    SetTransferSlotEnabled((int)arg0,0xd,0,1);
    if (arg0[0x25df] != '\0') {
      SetTransferSlotEnabled((int)arg0,0xb,1,0);
    }
    DrawTransferMessageText(arg0,0x700b2,0x700b1);
  }
  arg0[0x264c] = arg0[0x264c] & ~0x80u;
  return;
}

