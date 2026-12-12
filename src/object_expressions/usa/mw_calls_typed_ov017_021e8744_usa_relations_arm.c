/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectTransferChoiceNext ov017_021e8744_usa_relations
#define ZoomInGraphicsCanvas target_021e8598
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
extern void ZoomInGraphicsCanvas();

void SelectTransferChoiceNext(undefined *arg0,int arg1)

{
  if (*(int *)(arg0 + 0x1dd84) >= *(int *)(arg0 + 0x1dd90)) {
    if ('\0' == arg0[0x1cdce]) {
      return;
    }
    arg0[0x1cdce] = 0;
  }
  ZoomInGraphicsCanvas(arg0,(undefined *)arg1);
  return;
}

