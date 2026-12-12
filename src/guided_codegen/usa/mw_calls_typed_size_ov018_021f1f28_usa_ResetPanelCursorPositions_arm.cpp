/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetPanelCursorPositions ov018_021f1f28_usa_ResetPanelCursorPositions
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern const u8 target_0220ad1c[];
void SetSpriteAnimationIndex(void *, int), SetControlVisibility(void *, int),
    MoveWidgetToAbsolutePositionAlt(void *, int, int, int, int);
}

extern "C" void ResetPanelCursorPositions(u8 *scene) {
  short y;
  short x;

  (*(signed char *)(scene + 0x1C5D0)) = 0;
  (*(signed char *)(scene + 0x1C5D1)) = 0;
  (*(signed char *)(scene + 0x1C5D3)) = 0;
  SetSpriteAnimationIndex(scene + 0xDDBC, 0xAE);
  (*(short *)(scene + 0xDD0A)) = 0x6E;
  SetControlVisibility(scene + 0xAD5C, 0);
  y = (*(short *)(target_0220ad1c + 0x44));
  x = (*(short *)(target_0220ad1c + 0x42));
  MoveWidgetToAbsolutePositionAlt(scene + 0xABEC, x, (short)(y + 0x20), 8U, 4U);
  MoveWidgetToAbsolutePositionAlt(scene + 0xB114, x, y, 8U, 4U);
}
