/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferPromptOrResetSlot ov005_021eb9e0_usa_OpenTransferPromptOrResetSlot
#define gNoCallback target_020bfc00
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define TryOpenTransferPrompt target_022005a0
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_RequestOperationCEnabled target_020267d0
/* NAMES END */
typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback gNoCallback, target_02205a98;
int MarkTransferPromptRequestAndCheckIdle(u8 *), TryOpenTransferPrompt(u8 *, Callback, Callback),
    GetTransferContext_020263b8();
void Transfer_RequestOperationCEnabled(int, int);
}

extern "C" void OpenTransferPromptOrResetSlot(u8 *s) {
  if (MarkTransferPromptRequestAndCheckIdle(s) &&
      !TryOpenTransferPrompt(s, target_02205a98, gNoCallback)) {
    Transfer_RequestOperationCEnabled(GetTransferContext_020263b8(), 0);
  }
}
