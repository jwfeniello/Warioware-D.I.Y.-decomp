/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginTransferSelectionTransition ov005_021ef9ec_usa_BeginTransferSelectionTransition
#define gNoCallback target_020bfc00
#define DisableAllTransferSlots target_0220193c
#define SetTransferPanelCallback target_021fbcd8
#define StartTransferPromptAnimation target_02202800
#define SetTransferBrowserControlsVisibility target_021f46a4
#define UpdateTransferNumberWidgets target_02202f1c
#define LoadTransferScreenAssets target_021ef884
#define HideTransferPanel target_02202e40
#define SetTransferSlotEnabled target_0220185c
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
extern "C" {
void SetTransferBrowserControlsVisibility(u8 *), UpdateTransferNumberWidgets(u8 *, int),
    LoadTransferScreenAssets(u8 *, int, int);
}

extern "C" void
BeginTransferSelectionTransition(u8 *s, Callback next) {
  DisableAllTransferSlots(s);
  SetTransferPanelCallback(s, next, 1);
  StartTransferPromptAnimation(s, gNoCallback);
  SetTransferBrowserControlsVisibility(s);
  UpdateTransferNumberWidgets(s, 0);
  LoadTransferScreenAssets(s, 0, 1);
}
