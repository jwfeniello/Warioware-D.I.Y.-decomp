/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearCallbackWhenPreviewDone ov002_021e4984_usa_game_callback
#define gSaveManager target_021a2d24
#define UpdateSaveLoad target_0202c054
/* NAMES END */
class Owner;
typedef void (Owner::*Callback)();

struct Slot {
    unsigned char pad[0x5c];
    Callback callback;
};
extern "C" unsigned char gSaveManager[];
extern "C" unsigned char target_021a5d24[];
extern "C" int UpdateSaveLoad(void *, void *);
extern "C" void ClearCallbackWhenPreviewDone(void *, Slot *slot) {
    if (UpdateSaveLoad(gSaveManager, target_021a5d24)) {
        slot->callback = 0;
    }
}
