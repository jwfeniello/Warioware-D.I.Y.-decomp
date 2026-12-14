// Overlays: when the SDK starts one (after loading its image from the card),
// the runtime installs that overlay's trampolines first, so its static
// initialisers and every pointer into it reach native code.
#include "ds.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

#define HLE_FN(name) hle_##name
void port_unload_module(int module);

// FSOverlayInfo: the overlay table entry (id, RAM address, RAM size, BSS
// size, static initialiser table start and end, file id, flags).
enum { OV_ID = 0, OV_RAM = 4, OV_SINIT = 0x10, OV_SINIT_END = 0x14 };

int port_overlay_active[128];  // which overlays are running (for host-side features)

void HLE_FN(FS_StartOverlay)(u32 info) {
    u32 id = DS32(info + OV_ID);
    if (id < 128) port_overlay_active[id] = 1;
    if (port_verbose) port_log("overlay %u start at %08x", id, DS32(info + OV_RAM));
    port_install_module(MOD_OVERLAY + (int)id);
    mods_overlay_started(id);
    {
        extern int port_is_code(u32);
        extern u32 port_pristine32(u32);
        const char *pk = getenv("WWDIY_PEEK");
        const char *dd = getenv("WWDIY_OVDUMP");
        if (dd) {
            char name[512];
            snprintf(name, sizeof name, "%s/ov%03u.bin", dd, id);
            FILE *f = fopen(name, "wb");
            if (f) { fwrite((void *)(uintptr_t)DS32(info + OV_RAM), 1, DS32(info + 8), f); fclose(f); }
        }
        if (pk) {
            u32 a = (u32)strtoul(pk, 0, 16);
            port_log("peek %08x: mem %08x code %d shadow %08x", a, DS32(a), port_is_code(a), port_pristine32(a));
        }
    }
    for (u32 p = DS32(info + OV_SINIT); p && p < DS32(info + OV_SINIT_END); p += 4) {
        u32 fn = DS32(p);
        if (fn) ((void (*)(void))port_native(fn))();
    }
}

void HLE_FN(FS_EndOverlay)(u32 info) {
    u32 id = DS32(info + OV_ID);
    if (port_verbose) port_log("overlay %u end", id);
    if (id < 128) port_overlay_active[id] = 0;
    mods_overlay_ended(id);
    port_unload_module(MOD_OVERLAY + (int)id);
}
