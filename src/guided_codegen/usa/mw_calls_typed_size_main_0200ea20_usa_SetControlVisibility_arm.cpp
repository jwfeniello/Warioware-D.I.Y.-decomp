/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility main_0200ea20_usa_SetControlVisibility
/* NAMES END */

typedef unsigned char u8;
struct Bits {
  unsigned char b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
};
struct Control {
  u8 pad[32];
  Bits flags, state;
};
extern "C" void SetControlVisibility(Control *control,
                                                       u8 visible) {
  control->flags.b3 = visible;
  if (!control->flags.b3) {
    control->state.b5 = 0;
    control->state.b4 = 0;
    control->state.b6 = 0;
  }
}
