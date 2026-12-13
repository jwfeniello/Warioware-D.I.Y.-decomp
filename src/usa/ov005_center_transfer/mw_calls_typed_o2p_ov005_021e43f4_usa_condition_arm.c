/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DecrementTransferPageAndEnableSlots ov005_021e43f4_usa_condition
#define SetTransferSlotEnabled target_0220185c
#define DrawTransferMessageText target_021e452c
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;

extern void DrawTransferMessageText();
extern void SetTransferSlotEnabled();

void DecrementTransferPageAndEnableSlots(undefined *arg0)

{
  if (*(int *)(arg0 + 0x25e0) == 1) {
    SetTransferSlotEnabled(arg0,0xd,1,0);
    SetTransferSlotEnabled(arg0,0xe,0,1);
  }
  if (0 < *(int *)(arg0 + 0x25e0)) {
    *(int *)(arg0 + 0x25e0) = *(int *)(arg0 + 0x25e0) + -1;
  }
  if (*(int *)(arg0 + 0x25e0) == 0) {
    {
        int choice;
        switch (arg0[0x25df]) {
        default:
            choice = 0;
            break;
        case 0:
            choice = 1;
            break;
        }
        SetTransferSlotEnabled(arg0, choice, 1, 0);
    }
    SetTransferSlotEnabled(arg0,0xe,0,1);
  }
  DrawTransferMessageText(arg0,0x700b2,0x700b0);
  arg0[0x264c] = arg0[0x264c] & ~0x80u;
  return;
}
