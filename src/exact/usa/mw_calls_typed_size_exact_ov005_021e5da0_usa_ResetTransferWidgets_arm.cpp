/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetTransferWidgets ov005_021e5da0_usa_ResetTransferWidgets
#define UpdateTransferChoiceWidgets target_02201a5c
/* NAMES END */
typedef unsigned char u8;
struct Widget {
  u8 data[368];
};
struct Scene {
  u8 before[0x10194];
  Widget widgets[2];
};
extern "C" void UpdateTransferChoiceWidgets(void *, void *, int, int);

extern "C" void ResetTransferWidgets(Scene *s) {
  UpdateTransferChoiceWidgets(s, &s->widgets[0], 0, 1);
  Widget *w = s->widgets;
  UpdateTransferChoiceWidgets(s, &w[1], 0, 1);
}
