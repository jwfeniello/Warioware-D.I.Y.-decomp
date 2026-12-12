/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferPanelCallback ov005_021fbcd8_usa_callback_event
#define ChangeTransferPanel target_021fbe44
#define gNoCallback target_020bfc00
/* NAMES END */
typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
extern "C" Pair gNoCallback;
extern "C" void ChangeTransferPanel(void *);
typedef void (Receiver::*Callback)(int, u8, int);
extern "C" void SetTransferPanelCallback(u8 *self, Callback function,
                                                  u8 flag) {
  *(Callback *)(self + 0x2544) = function;
  self[0x254c] = flag;
  Receiver *obj = (Receiver *)self;
  if ((*(Callback *)(self + 0x2544))) {
    (obj->*(*(Callback *)(self + 0x2544)))(1, flag, 1);
  }
  ChangeTransferPanel(self);
}
