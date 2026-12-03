typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback target_02204fa0[], target_02206408, target_02205520,
    target_020bfc00;
int target_021fc6c4(u8 *), target_02200620(u8 *, Callback, Callback);
void target_0220276c(u8 *, Callback, int, int, int),
    target_021fc004(u8 *, int, Callback);
}

extern "C" void ov005_021f688c_usa_HandleTransferPromptFallback(u8 *s) {
  if (!target_021fc6c4(s) &&
      !target_02200620(s, target_02206408, target_02204fa0[177])) {
    target_0220276c(s, target_02205520, 1, 0, 1);
    target_021fc004(s, 0, target_020bfc00);
  }
}
