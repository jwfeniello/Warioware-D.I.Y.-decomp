/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetDefaultMusicControlPositions ov018_021f7338_usa_SetDefaultMusicControlPositions
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
typedef unsigned char u8;
struct Layout {
  short id, x, y;
  u8 extra[58];
};
extern "C" {
extern const Layout target_0220b29c[], target_0220b39c[], target_0220ae9c[],
    target_0220b09c[];
void MoveWidgetToAbsolutePositionAlt(u8 *, short, short, int, int);
}

extern "C" void SetDefaultMusicControlPositions(u8 *s) {
  *(int *)(s + 133612) = 0;
  *(int *)(s + 133616) = 0;
  MoveWidgetToAbsolutePositionAlt(s + 104532, target_0220b29c[0].x, target_0220b29c[0].y, 0, 4);
  MoveWidgetToAbsolutePositionAlt(s + 107108, target_0220b39c[2].x, target_0220b39c[2].y, 0, 4);
  *(int *)(s + 133624) = 3;
  MoveWidgetToAbsolutePositionAlt(s + 109532, target_0220ae9c[*(int *)(s + 133624)].x,
                  target_0220ae9c[*(int *)(s + 133624)].y, 0, 4);
  *(int *)(s + 133628) = 2;
  MoveWidgetToAbsolutePositionAlt(s + 112692, target_0220b09c[*(int *)(s + 133628)].x,
                  target_0220b09c[*(int *)(s + 133628)].y, 0, 4);
}
