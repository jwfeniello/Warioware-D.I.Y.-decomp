/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleTransferPromptFallback ov005_021f688c_usa_HandleTransferPromptFallback
#define gNoCallback target_020bfc00
#define ClearTransferPromptIfIdle target_021fc6c4
#define RouteTransferPrompt target_02200620
#define ConfigureTransferTransition target_0220276c
#define SetTransferPromptCallback target_021fc004
/* NAMES END */
typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback target_02204fa0[], target_02206408, target_02205520,
    gNoCallback;
int ClearTransferPromptIfIdle(u8 *), RouteTransferPrompt(u8 *, Callback, Callback);
void ConfigureTransferTransition(u8 *, Callback, int, int, int),
    SetTransferPromptCallback(u8 *, int, Callback);
}

extern "C" void HandleTransferPromptFallback(u8 *s) {
  if (!ClearTransferPromptIfIdle(s) &&
      !RouteTransferPrompt(s, target_02206408, target_02204fa0[177])) {
    ConfigureTransferTransition(s, target_02205520, 1, 0, 1);
    SetTransferPromptCallback(s, 0, gNoCallback);
  }
}
