/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateEditorHorizontalGuide ov017_021ee4b4_usa_UpdateEditorHorizontalGuide
#define SetControlVisibility target_0200ea20
#define GetGraphicsToolPaletteOffset target_021f5de8
#define DrawCanvasLine target_0201321c
#define ApplyGraphicsSelection target_021f1dd4
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
/* NAMES END */
typedef unsigned char u8;
class Receiver;
typedef void (Receiver::*Callback)();
extern "C" {
extern int target_021a2c88;
extern Callback target_020bfc00;
int GetGraphicsToolPaletteOffset(u8 *);
void DrawCanvasLine(u8 *, int, int, int, int, int), ApplyGraphicsSelection(u8 *),
    FinishGraphicsToolStep_021f4ea4(u8 *), SetControlVisibility(u8 *, int);
}

extern "C" void UpdateEditorHorizontalGuide(u8 *s) {
  short y = *(short *)(s + 0x1cc36) - (96 - *(int *)(s + 0x1dd58) / 2);
  int mode = GetGraphicsToolPaletteOffset(s);
  DrawCanvasLine(s + 0x1ce40 + target_021a2c88 * 256 +
                      *(int *)(s + 0x1dd40) * 128,
                  0, y, 192, y, mode);
  if (y <= -96) {
    ApplyGraphicsSelection(s);
    FinishGraphicsToolStep_021f4ea4(s);
    *(int *)(s + 0x1cd94) = 0;
    *(Callback *)(s + 0x1cc7c) = target_020bfc00;
    SetControlVisibility(s + 0x1cab0, 0);
    SetControlVisibility(s + 0x1cc20, 0);
  }
}
