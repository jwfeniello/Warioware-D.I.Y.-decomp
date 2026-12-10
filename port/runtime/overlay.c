// Overlays: when the SDK starts one (after loading its image from the card),
// the runtime installs that overlay's trampolines first, so its static
// initialisers and every pointer into it reach native code.
#include "ds.h"

#define HLE_FN(name) hle_##name
void port_unload_module(int module);

// FSOverlayInfo: the overlay table entry (id, RAM address, RAM size, BSS
// size, static initialiser table start and end, file id, flags).
enum { OV_ID = 0, OV_RAM = 4, OV_SINIT = 0x10, OV_SINIT_END = 0x14 };

void HLE_FN(FS_StartOverlay)(u32 info) {
    u32 id = DS32(info + OV_ID);
    if (port_verbose) port_log("overlay %u start at %08x", id, DS32(info + OV_RAM));
    port_install_module(MOD_OVERLAY + (int)id);
    for (u32 p = DS32(info + OV_SINIT); p && p < DS32(info + OV_SINIT_END); p += 4) {
        u32 fn = DS32(p);
        if (fn) ((void (*)(void))port_native(fn))();
    }
}

void HLE_FN(FS_EndOverlay)(u32 info) {
    u32 id = DS32(info + OV_ID);
    if (port_verbose) port_log("overlay %u end", id);
    port_unload_module(MOD_OVERLAY + (int)id);
}
