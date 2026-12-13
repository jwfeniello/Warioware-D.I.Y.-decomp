/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferPromptIfReady ov005_021ecc04_usa_OpenTransferPromptIfReady
#define gNoCallback target_020bfc00
#define TryOpenTransferPrompt target_022005a0
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
/* NAMES END */
typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback gNoCallback, target_02205380;
int TryOpenTransferPrompt(u8 *, Callback, Callback);
int MarkTransferPromptRequestAndCheckIdle(u8 *);
}

extern "C" void OpenTransferPromptIfReady(u8 *s) {
  if (MarkTransferPromptRequestAndCheckIdle(s))
    TryOpenTransferPrompt(s, target_02205380, gNoCallback);
}
