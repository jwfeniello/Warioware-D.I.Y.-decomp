/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyFriendFlags ov005_021ffffc_usa_m2c_sweep_sp2p4_natural_o2p
#define GetTransferHolder target_020263b8
#define Transfer_IsUserDataDirty target_02026428
#define Transfer_IsFriendRegistered target_02026624
#define Transfer_IsFriendMutual target_02026634
#define Transfer_IsFriendRecordValid target_02026644
#define CopyWifiDataToSave target_02200088
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern unsigned char *gCenterWork;
int GetTransferHolder();
int Transfer_IsUserDataDirty();
signed char Transfer_IsFriendRegistered();
signed char Transfer_IsFriendMutual();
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

    worker = GetTransferHolder();
    i = 0;
    do {
        ((CenterWifiWork *) &gCenterWork[i])->friendUsed[0] = Transfer_IsFriendRegistered(worker, i);
        ((CenterWifiWork *) &gCenterWork[i])->friendMutual[0] = Transfer_IsFriendMutual(worker, i);
        valid = Transfer_IsFriendRecordValid(worker, i);
        entry = (CenterWifiWork *) &gCenterWork[i];
        i += 1;
        entry->friendValid[0] = valid;
    } while (i < CENTER_FRIENDS);
    if (Transfer_IsUserDataDirty(worker) == 0) {
        return;
    }
    CopyWifiDataToSave(scene);
}
