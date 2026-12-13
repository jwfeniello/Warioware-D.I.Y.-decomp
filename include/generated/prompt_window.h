#ifndef DIY_PROMPT_WINDOW_H
#define DIY_PROMPT_WINDOW_H
typedef unsigned char u8;
class PromptReceiver;
typedef void (PromptReceiver::*PromptCallback)(u8 *);
struct PromptLayer {
  int unused;
  void *background;
};
extern "C" {
extern PromptLayer target_021a0ae4;
extern PromptCallback target_020bfc00;
int target_02037f5c(u8 *, int, int, int, int, int, u8 *, int);
void target_0200ea20(u8 *, int), target_02011960(u8 *, int, int);
void target_0208b14c(void *, int, int, int, int, int, int, int);
}
#endif
