/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearCallbackWhenPreviewDone ov002_021e4984_usa_game_callback
#define UpdatePreviewWorker target_0202c054
/* NAMES END */
class Owner;
typedef void (Owner::*Callback)();

struct Slot {
    unsigned char pad[0x5c];
    Callback callback;
};
extern "C" unsigned char target_021a2d24[];
extern "C" unsigned char target_021a5d24[];
extern "C" int UpdatePreviewWorker(void *, void *);
extern "C" void ClearCallbackWhenPreviewDone(void *, Slot *slot) {
    if (UpdatePreviewWorker(target_021a2d24, target_021a5d24)) {
        slot->callback = 0;
    }
}
