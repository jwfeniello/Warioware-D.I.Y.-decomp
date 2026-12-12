/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeTransferPrompt ov005_021ffb5c_usa_InitializeTransferPrompt
#define gNoCallback target_020bfc00
#define ResetTransferPromptFields target_021fff00
#define InitializeTransferPromptLists target_021ffbb4
#define DispatchTransferPromptCallback target_021ffc0c
#define SetTransferPromptCallback target_021fc004
/* NAMES END */
typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback gNoCallback;
void ResetTransferPromptFields(u8 *), InitializeTransferPromptLists(u8 *), DispatchTransferPromptCallback(u8 *),
    SetTransferPromptCallback(u8 *, int, Callback);
}

extern "C" void InitializeTransferPrompt(u8 *s,
                                                            Callback cb) {
  *(Callback *)(s + 0x2590) = cb;
  ResetTransferPromptFields(s);
  SetTransferPromptCallback(s, 0, gNoCallback);
  InitializeTransferPromptLists(s);
  DispatchTransferPromptCallback(s);
}
