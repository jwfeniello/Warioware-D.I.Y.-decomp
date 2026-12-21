#include "wwdiy/dwc_move.h"

/* The retail copies of functions of this file: calls have to name them by address. */
#define DWCi_Acc_IsBuddyData_ target_02244e40
#define DWCi_Acc_IsBuddyFlag_ target_02244ea4
int DWCi_Acc_IsBuddyData_(const FriendData *data);
int DWCi_Acc_IsBuddyFlag_(const FriendData *data);

/* A buddy of ours in the friend list: a profile that is one, with the flag. */
int DWC_IsBuddyFriendData(const FriendData *data)
{
    if (DWCi_Acc_IsBuddyData_(data) && DWCi_Acc_IsBuddyFlag_(data)) {
        return 1;
    }
    return 0;
}

int DWCi_Acc_IsBuddyFlag(const FriendData *data)
{
    if ((DWCi_Acc_GetFlags(data) & ACC_BUDDY_FLAG) == ACC_BUDDY_FLAG) {
        return 1;
    }
    return 0;
}

/* Whether a friend key is a correct one for the game of this user data. */
int DWC_CheckFriendKey(const UserData *user, u64 friendKey)
{
    return DWC_Acc_CheckFriendKey(friendKey, user->gameCode, 1);
}

void DWCi_Acc_SetFlags(FriendData *data, u32 flags)
{
    DWCi_Acc_SetMaskBits(&data->flags, flags, ACC_FLAGS_SHIFT, ACC_FLAGS_MASK);
}

/* Lets the DS's power LED show that the wireless is on, unless it does. */
void DWCi_SetLedWireless(void)
{
    int blink;

    if (PM_GetLEDPattern(&blink) != 0) {
        return;
    }
    if (blink == 0xF) {
        return;
    }
    PMi_SendLEDPatternCommand(0xF);
}

/* Flag 4 without the buddy flag. */
int DWCi_Acc_IsFlag4Only(const FriendData *data)
{
    int flags;

    flags = DWCi_Acc_GetFlags(data);
    if ((flags & ACC_FLAG_4) == ACC_FLAG_4 && (flags & ACC_BUDDY_FLAG) != ACC_BUDDY_FLAG) {
        return 1;
    }
    return 0;
}

/* Starts DWC in the memory at `work`: the settings in the flash memory, this
 * DS's Wi-Fi user ID (made when there is none) and GameSpy's memory. Returns
 * 1 when an ID was made, 2 (with a new ID) or 3 when the settings were
 * broken, else 0. */
int DWC_Init(void *work)
{
    int status;
    int result;
    int newId;

    newId = 0;
    KeepVersionText((const char *)0x02000C18);
    status = DWC_BM_Init(work);
    if (DWC_Auth_CheckWiFiIDNeedCreate() != 0) {
        DWCi_AUTH_MakeWiFiID(work);
        newId = 1;
    }
    if (status < 0) {
        if (newId != 0) {
            result = 2;
        } else {
            result = 3;
        }
    } else if (newId != 0) {
        result = 1;
    } else {
        result = 0;
    }
    gsiMemoryCallbacksSet(DWCi_GsMalloc, DWCi_GsFree, DWCi_GsRealloc, DWCi_GsMemalign);
    return result;
}

/* Whether this is a profile that has become a buddy. */
int DWCi_Acc_IsBuddyData(const FriendData *data)
{
    int isBuddy;

    if (DWCi_Acc_GetFlag_DataType(data) == ACC_PROFILE_ID) {
        if ((DWCi_Acc_GetFlags(data) & ACC_IS_BUDDY) == ACC_IS_BUDDY) {
            isBuddy = 1;
        } else {
            isBuddy = 0;
        }
        return isBuddy;
    }
    return 0;
}

void DWCi_SetLedNormal(void)
{
    PMi_SendLEDPatternCommand(1);
}

int DWCi_Acc_IsFlag5(const FriendData *data)
{
    if ((DWCi_Acc_GetFlags(data) & ACC_FLAG_5) == ACC_FLAG_5) {
        return 1;
    }
    return 0;
}

void DWCi_TSKlDeleteEx(int list, UtilTask *task)
{
    task_deleteTcb(list, task);
}

/* enum AccDataType */
int DWC_GetFriendDataType(const FriendData *data)
{
    return DWCi_Acc_GetFlag_DataType(data);
}
