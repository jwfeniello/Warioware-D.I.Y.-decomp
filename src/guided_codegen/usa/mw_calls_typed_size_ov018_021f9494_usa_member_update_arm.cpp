/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InvokeCallbackAndRefreshChild ov018_021f9494_usa_member_update
#define DynamicCast target_020b6384
#define HideTransferPromptControls target_020387d4
/* NAMES END */
typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
extern "C" u8 target_020c0544[], target_020c165c[];
extern "C" void *DynamicCast(void *, void *, void *, int);
extern "C" void HideTransferPromptControls(void *);
typedef void (Receiver::*Callback)(void *);
extern "C" void InvokeCallbackAndRefreshChild(u8 *self) {
  Receiver *obj = *(Receiver **)(self + 8);
  if (obj && (*(Callback *)(self + 0x34f4)))
    (obj->*(*(Callback *)(self + 0x34f4)))(self);
  void *p = *(void **)(self + 8);
  if (p)
    p = DynamicCast(p, target_020c0544, target_020c165c, -1);
  if (p)
    HideTransferPromptControls(p);
}
