/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRegionPreviewIcon ov019_02205fc4_usa_register_locals
#define SetCanvasPixel target_01ff89bc
#define ClampInt_021e93b8 target_021e93b8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
extern void SetCanvasPixel();
extern void ClampInt_021e93b8();
void DrawRegionPreviewIcon(int editor, int left, int top,
                                        int right, int bottom, int surface,
                                        int originX, int originY)

{
  register int i;
  int insetLeft;
  int insetTop;
  int insetRight;
  int insetBottom;
  register int rightCopy;

  i = 0;
  rightCopy = right;
  do {
    SetCanvasPixel((undefined *)surface, originX + i, originY, 4);
    SetCanvasPixel((undefined *)surface, originX + i, originY + 0xd, 4);
    i = i + 1;
  } while (i < 0x14);
  i = 1;
  do {
    SetCanvasPixel((undefined *)surface, originX, originY + i, 4);
    SetCanvasPixel((undefined *)surface, originX + 0x13, originY + i, 4);
    i = i + 1;
  } while (i < 0xd);
  insetLeft = ((s32)(left * 0x14) / (s32)(0xc0));
  insetTop = (int)(top * 0xe + ((uint)(top * 0xe >> 6) >> 0x19)) >> 7;
  insetRight = ((s32)(right * 0x14) / (s32)(0xc0));
  insetBottom = (int)(bottom * 0xe + ((uint)(bottom * 0xe >> 6) >> 0x19)) >> 7;
  ClampInt_021e93b8((undefined *)&insetLeft, 1, 0x12);
  ClampInt_021e93b8((undefined *)&insetTop, 1, 0xc);
  ClampInt_021e93b8((undefined *)&insetRight, 1, 0x12);
  ClampInt_021e93b8((undefined *)&insetBottom, 1, 0xc);
  for (i = insetLeft; i <= insetRight; i = i + 1) {
    SetCanvasPixel((undefined *)surface, originX + i, originY + insetTop, 7);
    SetCanvasPixel((undefined *)surface, originX + i, originY + insetBottom,
                    7);
  }
  for (i = insetTop; i <= insetBottom; i = i + 1) {
    SetCanvasPixel((undefined *)surface, originX + insetLeft, originY + i, 7);
    SetCanvasPixel((undefined *)surface, originX + insetRight, originY + i, 7);
  }
  return;
}
