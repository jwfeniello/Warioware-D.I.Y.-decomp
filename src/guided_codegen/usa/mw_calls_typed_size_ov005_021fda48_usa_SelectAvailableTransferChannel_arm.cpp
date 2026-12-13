/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectAvailableTransferChannel ov005_021fda48_usa_SelectAvailableTransferChannel
#define gMpMgr target_021a2b34
#define CopyChannelPeerRecord target_0201dffc
#define RefreshTransferPanelEntrySprites target_02201b00
/* NAMES END */
typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
struct Widget {
  u8 data[368];
};
extern "C" {
extern u8 *gMpMgr;
extern Callback target_022055f8;
int CopyChannelPeerRecord(u8 *, int);
void RefreshTransferPanelEntrySprites(u8 *, Widget *, Callback);
}

extern "C" void
SelectAvailableTransferChannel(u8 *s, Widget *selected) {
  int found = 0;
  for (unsigned i = 0; i <= 2; i++) {
    if (selected == ((Widget *)(s + 0x94ac)) + i) {
      if (CopyChannelPeerRecord(gMpMgr, i)) {
        *(int *)(s + 0x25a4) = i;
        found = 1;
      }
      break;
    }
  }
  if (found) {
    RefreshTransferPanelEntrySprites(s, selected, target_022055f8);
    s[0x25a1] = 0;
  }
}
