/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NormalizeTransferModeAndCallback ov005_021fa36c_usa_callback_event
#define gSaveManager target_021a2d24
#define NormalizeTransferMode target_0220247c
#define LoadTransferRecordArchive target_0202b44c
#define ResetTransferSelectionPreview_StoredMode target_021f9f98
#define gNoCallback target_020bfc00
/* NAMES END */
typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
extern "C" Pair gNoCallback;
extern "C" void *target_021a2b80;
extern "C" u8 gSaveManager[];
extern "C" int NormalizeTransferMode(void *);
extern "C" void LoadTransferRecordArchive(void *, int);
extern "C" void ResetTransferSelectionPreview_StoredMode(void *, int);
typedef void (Receiver::*Callback)();
extern "C" void NormalizeTransferModeAndCallback(u8 *self) {
  LoadTransferRecordArchive(gSaveManager, NormalizeTransferMode(target_021a2b80));
  Receiver *obj = (Receiver *)self;
  if ((*(Callback *)(self + 0x2568))) {
    (obj->*(*(Callback *)(self + 0x2568)))();
  } else
    ResetTransferSelectionPreview_StoredMode(self, 0);
}
