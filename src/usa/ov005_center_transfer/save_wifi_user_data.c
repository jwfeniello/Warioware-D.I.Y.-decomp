#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_data.h"

 GetTransferHolder();
 WriteSaveAndWait();
 CopyFriendFlags();
 CopyWifiDataToSave();
extern int gSaveManagerHigh;
int Transfer_IsUserDataDirty();            /* statusUserDataDirty */

/* Writes the Wi-Fi user data and the roster to the card if they changed or
 * `force` is set; the dialogue answers TRANSFER_EVENT_SAVE with it. Returns 2,
 * done. */
int SaveWifiUserData(CenterScene *scene, int force) {
    GetTransferHolder();
    CopyFriendFlags(scene);
    GetTransferHolder();
    if ((force != 0) || (Transfer_IsUserDataDirty() != 0)) {
        CopyWifiDataToSave(scene);
        ((SaveManagerHigh *) &gSaveManagerHigh)->dirty = 1U;
    }
    if (((SaveManagerHigh *) &gSaveManagerHigh)->dirty != 0) {
        WriteSaveAndWait(&gSaveManager);
    }
    return 2;
}
