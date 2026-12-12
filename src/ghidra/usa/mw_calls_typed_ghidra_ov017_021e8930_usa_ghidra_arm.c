/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectTransferChoicePrev ov017_021e8930_usa_ghidra
#define ZoomOutGraphicsCanvas target_021e877c
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
extern void ZoomOutGraphicsCanvas();

void SelectTransferChoicePrev(undefined *arg0,int arg1)

{
  if (*(int *)(arg0 + 0x1dd84) <= *(int *)(arg0 + 0x1dd94)) {
    if (arg0[0x1cdce] == '\0') {
      return;
    }
    arg0[0x1cdce] = 0;
  }
  ZoomOutGraphicsCanvas(arg0,(undefined *)arg1);
  return;
}

