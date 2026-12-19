/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWC_CanChangeFriendList ov030_02218f98_usa_m2c_abi_sweep_sp2p4_natural
#define DWC_DeleteBuddyFriendData ov030_02218fcc_usa_m2c_abi_sweep_sp2p4_natural
#define DWC_SetBuddyFriendCallback ov030_02219060_usa_m2c_abi_sweep_sp2p4_natural
#define DWCi_SetGPStatus ov030_022197a0_usa_m2c_abi_sweep_sp2p4_natural
#define gFriendState target_02252a08
#define DWCi_GetUserData target_02218530
#define DWCi_CheckLogin target_02218df8
#define gpDeleteBuddy target_0205ddc8
#define MI_CpuFill8 target_0209561c
#define gpIsBuddy target_0205dd50
#define gpSetStatusA target_0205de24
#define DWC_GetGsProfileId target_02245634
/* NAMES END */
#include "wwdiy/dwc_core.h"

typedef struct GpConnection {  /* GameSpy's GPIConnection */
    u8 unused_000[0x23c];
    s32 lastStatus;            /* 0x23C */
    u8 unused_240[0x178];
    char lastStatusString[256];    /* 0x3B8 */
    char lastLocationString[256];  /* 0x4B8 */
} GpConnection;

#define GP_CONNECTION ((GpConnection **) gFriendState.control->gpConnection)

void gpDeleteBuddy();
void MI_CpuFill8();
extern FriendState gFriendState;
extern s32 DWCi_GetUserData();
extern s32 DWCi_CheckLogin();
s32 gpIsBuddy();
s32 gpSetStatusA();
s32 DWC_GetGsProfileId();

/* Whether the game may change its friend list: not while it is updated. */
s32 DWC_CanChangeFriendList(void) {
    if ((gFriendState.control != NULL) && ((u32) (u8) (gFriendState.control->updateState + 0xFF) <= 1U)) {
        return 0;
    }
    return 1;
}

/* Removes a friend: from the server's buddy list, and clears the entry. */
void DWC_DeleteBuddyFriendData(DwcFriendData *friendData) {
    s32 profileId;

    if ((gFriendState.control != NULL) && (DWCi_CheckLogin() != 0) && (DWCi_GetUserData() != 0)) {
        profileId = DWC_GetGsProfileId(DWCi_GetUserData(), friendData);
        if ((profileId != 0) && (profileId != -1)) {
            if (gpIsBuddy(gFriendState.control->gpConnection, profileId) != 0) {
                gpDeleteBuddy(gFriendState.control->gpConnection, profileId);
            }
        }
    }
    MI_CpuFill8(friendData, 0, sizeof(DwcFriendData));
}

/* The callback for "somebody of the list is now a friend on both sides". */
s32 DWC_SetBuddyFriendCallback(BuddyFriendCallback callback, void *param) {
    if (gFriendState.control == NULL) {
        return 0;
    }
    gFriendState.control->buddyCallback = callback;
    gFriendState.control->buddyParam = param;
    return 1;
}

/* Tells the friends what this DS is doing. -1 or NULL leave the status or
 * one of the strings as it was. */
s32 DWCi_SetGPStatus(s32 newStatus, const char *newStatusString, const char *newLocationString) {
    const char *statusString;
    const char *locationString;
    s32 status;

    status = newStatus;
    statusString = newStatusString;
    locationString = newLocationString;
    if ((gFriendState.control == NULL) || (DWCi_CheckLogin() == 0)) {
        return 0;
    }
    if (status == -1) {
        status = (*GP_CONNECTION)->lastStatus;
    }
    if (statusString == NULL) {
        statusString = (*GP_CONNECTION)->lastStatusString;
    }
    if (locationString == 0) {
        locationString = (*GP_CONNECTION)->lastLocationString;
    }
    return gpSetStatusA(gFriendState.control->gpConnection, status, statusString, locationString);
}
