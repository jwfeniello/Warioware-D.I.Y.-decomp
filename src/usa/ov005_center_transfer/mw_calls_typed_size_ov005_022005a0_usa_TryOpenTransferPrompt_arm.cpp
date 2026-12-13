/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TryOpenTransferPrompt ov005_022005a0_usa_TryOpenTransferPrompt
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define IsTransferWidgetInactive target_02202b90
#define RouteTransferPrompt target_02200620
/* NAMES END */
typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern u8 gTouchInput[];
u8 *GetTouchPosition(u8 *);
int IsTransferWidgetInactive(u8 *), RouteTransferPrompt(u8 *, Callback, Callback);
}

extern "C" int TryOpenTransferPrompt(u8 *s, Callback first,
                                                        Callback second) {
  if (!IsTransferWidgetInactive(s))
    return 0;
  if ((*(unsigned short *)(GetTouchPosition(gTouchInput) + 4) ? 1 : 0))
    return 0;
  return RouteTransferPrompt(s, first, second);
}
