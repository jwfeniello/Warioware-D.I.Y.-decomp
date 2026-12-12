/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowNextWidgetPair ov016_021e1f44_usa_ShowNextWidgetPair
#define SetControlVisibility target_0200ea20
#define AnimateSceneWidgetExit target_021e2d30
/* NAMES END */
typedef unsigned char u8;
struct Widget {
  u8 bytes[368];
};
extern "C" {
void SetControlVisibility(u8 *, int), AnimateSceneWidgetExit(u8 *, u8 *);
}

extern "C" void ShowNextWidgetPair(u8 *s) {
  int i = *(int *)(s + 0xc6e0) * 2;
  u8 *first = ((Widget *)(s + 0x7358))[i].bytes;
  SetControlVisibility(first, 1);
  u8 *second = ((Widget *)(s + 0x7358))[i + 1].bytes;
  SetControlVisibility(second, 1);
  AnimateSceneWidgetExit(s, first);
  AnimateSceneWidgetExit(s, second);
  *(int *)(s + 0xc6e0) = (*(int *)(s + 0xc6e0) + 1) % 8;
}
