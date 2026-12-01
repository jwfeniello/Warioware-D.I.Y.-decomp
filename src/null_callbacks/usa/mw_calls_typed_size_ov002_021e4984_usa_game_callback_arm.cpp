class Owner;
typedef void (Owner::*Callback)();

struct Slot {
    unsigned char pad[0x5c];
    Callback callback;
};
extern "C" unsigned char target_021a2d24[];
extern "C" unsigned char target_021a5d24[];
extern "C" int target_0202c054(void *, void *);
extern "C" void ov002_021e4984_usa_game_callback(void *, Slot *slot) {
    if (target_0202c054(target_021a2d24, target_021a5d24)) {
        slot->callback = 0;
    }
}
