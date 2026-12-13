/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectTransferListWidget_021f7ecc ov005_021f7ecc_usa_SelectTransferListWidget
#define RefreshTransferPanelEntrySprites target_02201b00
#define RefreshTransferSlotActions target_021f8304
#define DrawTransferEntryStatusText target_021f84b0
#define gNoCallback target_020bfc00
#define SetTransferPanelCallback target_021fbcd8
#define StartTransferPromptAnimation target_02202800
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

extern "C" void SelectTransferListWidget_021f7ecc(u8 *s,
                                                            u8 *selected) {
  int index = -1;
  for (int i = 0; i < 5; ++i) {
    if (selected == s + 0x9b44 + i * 368) {
      index = i;
      break;
    }
  }
  if (index < 0 || index == target_021a2b84)
    return;
  target_021a2b84 = index;
  RefreshTransferPanelEntrySprites(s, selected, target_02205468);
  RefreshTransferSlotActions(s);
  DrawTransferEntryStatusText(s);
}
