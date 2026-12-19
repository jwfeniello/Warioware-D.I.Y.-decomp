/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyFriendFlags ov005_021ffffc_usa_m2c_sweep_sp2p4_natural_o2p
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_GetByte31F8 target_02026428
#define Transfer_IsNetworkEntryFlag1Set target_02026624
#define Transfer_IsNetworkEntryFlag2Set target_02026634
#define Transfer_IsFriendRecordValid target_02026644
#define CopyWifiDataToSave target_02200088
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern unsigned char *gCenterWork;
int GetTransferContext_020263b8();
int Transfer_GetByte31F8();
signed char Transfer_IsNetworkEntryFlag1Set();
signed char Transfer_IsNetworkEntryFlag2Set();
signed char Transfer_IsFriendRecordValid();
void CopyWifiDataToSave();

/* Reads each friend's state from the worker (friendUsed, friendMutual,
 * friendValid), and copies the Wi-Fi data to the save record if the worker has
 * changed it. */
void CopyFriendFlags(CenterScene *scene) {
    int worker;
    signed char valid;
    unsigned int i;
    CenterWifiWork *entry;

    worker = GetTransferContext_020263b8();
    i = 0;
    do {
        ((CenterWifiWork *) &gCenterWork[i])->friendUsed[0] = Transfer_IsNetworkEntryFlag1Set(worker, i);
        ((CenterWifiWork *) &gCenterWork[i])->friendMutual[0] = Transfer_IsNetworkEntryFlag2Set(worker, i);
        valid = Transfer_IsFriendRecordValid(worker, i);
        entry = (CenterWifiWork *) &gCenterWork[i];
        i += 1;
        entry->friendValid[0] = valid;
    } while (i < CENTER_FRIENDS);
    if (Transfer_GetByte31F8(worker) == 0) {
        return;
    }
    CopyWifiDataToSave(scene);
}
