/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectTransferModeCallback ov005_021f1684_usa_SelectTransferModeCallback
#define gNoCallback target_020bfc00
#define SetTransferPanelCallback target_021fbcd8
#define StartTransferPromptAnimation target_02202800
#define RefreshTransferPanelEntrySprites target_02201b00
#define RefreshTransferSlotActions target_021f8304
#define DrawTransferEntryStatusText target_021f84b0
/* NAMES END */
typedef unsigned char u8;
struct Screen;
typedef void (Screen::*Callback)();
extern "C" {
extern Callback gNoCallback, target_02204fa0[], target_02205468;
extern int target_021a2b84;
void SetTransferPanelCallback(u8 *, Callback, int), StartTransferPromptAnimation(u8 *, Callback),
    RefreshTransferPanelEntrySprites(u8 *, u8 *, Callback), RefreshTransferSlotActions(u8 *),
    DrawTransferEntryStatusText(u8 *);
}

extern "C" void SelectTransferModeCallback(u8 *s) {
  Callback action = gNoCallback;
  int mode = *(int *)(s + 0x25f0);
  switch (mode) {
  case 0:
    action = target_02204fa0[252];
    break;
  case 1:
    action = target_02204fa0[251];
    break;
  }
  SetTransferPanelCallback(s, action, 1);
  StartTransferPromptAnimation(s, gNoCallback);
}
