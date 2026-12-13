/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginTransferPromptTransition ov005_021ee264_usa_BeginTransferPromptTransition
#define gNoCallback target_020bfc00
#define HideTransferPanel target_02202e40
#define DisableAllTransferSlots target_0220193c
#define SetTransferSlotEnabled target_0220185c
#define SetTransferPanelCallback target_021fbcd8
#define StartTransferPromptAnimation target_02202800
/* NAMES END */
typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback gNoCallback;
void HideTransferPanel(u8 *), DisableAllTransferSlots(u8 *),
    SetTransferSlotEnabled(u8 *, int, int, int), SetTransferPanelCallback(u8 *, Callback, int),
    StartTransferPromptAnimation(u8 *, Callback);
}

extern "C" void
BeginTransferPromptTransition(u8 *s, Callback next) {
  HideTransferPanel(s);
  DisableAllTransferSlots(s);
  SetTransferSlotEnabled(s, 2, 1, 1);
  SetTransferPanelCallback(s, next, 0);
  StartTransferPromptAnimation(s, gNoCallback);
}
