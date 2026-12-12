/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PositionSoundPanelWidget ov018_021eb3a4_usa_PositionSoundPanelWidget
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;
struct Point {
  int x, y;
};
extern "C" {
extern u8 target_02207820[];
void SetEntryAnimation(u8 *, int, int);
}

extern "C" void PositionSoundPanelWidget(u8 *scene) {
  u8 *widget = scene + 0x3ccc;
  if (*(int *)(scene + 0x2b74c) == 0) {
    SetEntryAnimation(widget, 0, 0);
    Point pt = *(Point *)(target_02207820 + 0xe0);
    pt.y -= 112;
    *(int *)(widget + 0x6c) = pt.x;
    *(int *)(widget + 0x70) = pt.y;
  }
  if (*(int *)(scene + 0x2b74c) == 16) {
    SetEntryAnimation(widget, 1, 0);
    Point pt = *(Point *)(target_02207820 + 0x358);
    pt.y -= 112;
    *(int *)(widget + 0x6c) = pt.x;
    *(int *)(widget + 0x70) = pt.y;
  }
}
