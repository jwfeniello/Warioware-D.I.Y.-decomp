/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocMpBuffer main_0201e23c_usa_m2c_abi_sweep_sp2p4_natural
#define ReleaseMpBuffer main_0201e2ac_usa_m2c_abi_sweep_sp2p4_natural
#define MpAssertFailed target_0201856c
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

/* Allocates a buffer with the game's allocator; it must succeed and give
 * memory aligned to 32 bytes. */
int AllocMpBuffer(MpMgr *session, unsigned size)
{
    void *(*allocate)(unsigned size);
    int buffer = 0;

    if (MP_MEMORY(session)->allocate == 0) {
        MpAssertFailed(0x176A);
    }
    allocate = MP_MEMORY(session)->allocate;
    if (allocate != 0) {
        buffer = (int)allocate(size);
    }
    if (buffer == 0) {
        MpAssertFailed(0x176D);
    }
    if (buffer & 0x1F) {
        MpAssertFailed(0x176E);
    }
    return buffer;
}

/* Frees a buffer with the game's free function. */
void ReleaseMpBuffer(MpMgr *session, void *buffer)
{
    void (*release)(void *buffer);

    if (MP_MEMORY(session)->release == 0) {
        MpAssertFailed(0x1774);
    }
    if (buffer == 0) {
        MpAssertFailed(0x1775);
    }
    release = MP_MEMORY(session)->release;
    if (release != 0 && buffer != 0) {
        release(buffer);
    }
}
