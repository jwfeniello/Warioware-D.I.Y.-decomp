/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferPromptOrClearSelection ov005_021f1370_usa_OpenTransferPromptOrClearSelection
#define GetTransferContext_020263b8 target_020263b8
#define gNoCallback target_020bfc00
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define TryOpenTransferPrompt target_022005a0
#define Transfer_RequestOperationCEnabled target_020267d0
#define Transfer_RequestOperationBEnabled target_020266e4
/* NAMES END */
typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback gNoCallback, target_02205220;
int MarkTransferPromptRequestAndCheckIdle(u8 *), TryOpenTransferPrompt(u8 *, Callback, Callback),
    GetTransferContext_020263b8();
void Transfer_RequestOperationCEnabled(int, int), Transfer_RequestOperationBEnabled(int, int);
}

extern "C" void OpenTransferPromptOrClearSelection(u8 *s) {
  if (MarkTransferPromptRequestAndCheckIdle(s) &&
      !TryOpenTransferPrompt(s, target_02205220, gNoCallback)) {
    Transfer_RequestOperationCEnabled(GetTransferContext_020263b8(), 0);
    Transfer_RequestOperationBEnabled(GetTransferContext_020263b8(), 0);
  }
}
