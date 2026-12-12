/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionSoundPatternCursor ov018_021f3460_usa_PositionSoundPatternCursor
#define GetArrangementBarX target_021f44b0
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define IsArrangementMode5 target_021f7928
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */

typedef unsigned char u8;
extern "C" {
extern short target_0220b5de[];
extern int target_021a2bf4, target_021a2bfc;
int IsArrangementMode5(u8 *);
short GetArrangementBarX(u8 *, int);
void UpdateAnimationTimer(u8 *), SetWidgetPosition(u8 *, short, short),
    MoveWidgetToAbsolutePositionAlt(u8 *, short, short, int, int);
}
extern "C" void PositionSoundPatternCursor(u8 *editor,
                                                              int immediate) {
  short x, y;
  if (IsArrangementMode5(editor)) {
    int index = target_021a2bf4;
    x = target_0220b5de[(index + 25) * 32];
    y = GetArrangementBarX(editor, index);
  } else {
    int index = target_021a2bfc;
    x = target_0220b5de[(index + 25) * 32];
    y = GetArrangementBarX(editor, index);
  }
  if (immediate) {
    UpdateAnimationTimer(editor + 0x12d00);
    *(short *)(editor + 0x12cf0) = x;
    *(short *)(editor + 0x12cf2) = y;
    SetWidgetPosition(editor + 0x12cdc, 0, 0);
    UpdateAnimationTimer(editor + 0x12fe0);
    *(short *)(editor + 0x12fd0) = x + 10;
    *(short *)(editor + 0x12fd2) = y;
    SetWidgetPosition(editor + 0x12fbc, 0, 0);
  } else
    MoveWidgetToAbsolutePositionAlt(editor + 0x12cdc, x, y, 8, 4);
}
