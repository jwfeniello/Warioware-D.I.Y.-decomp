#include "wwdiy/dwc_core.h"
#include "wwdiy/decls/main_lib_nitro.h"

void gpAuthBuddyRequest();
void gpDenyBuddyRequest();
void DWCi_Acc_SetBuddyFlag();
void DWCi_Acc_SetFlag4();
void DWC_SetGsProfileId();
void DWC_LoginIdToUserName();
extern char gGameCodeFormat[]; /* "%c%c%c%c" */
extern FriendState gFriendState;
s32 memcmp();
unsigned short strcmp();
s32 DWCi_GPSendBuddyRequest();
s32 DWC_IsBuddyFriendData();
s32 DWC_GetFriendDataType();
s32 DWC_GetGsProfileId();
DwcUserData *DWCi_GetUserData();

/* Friend number i, by its offset i * 0xC. */
#define FRIEND ((s32) gFriendState.control->friends + offset)

#pragma optimize_for_size off

/* The profile of somebody who wants to be a buddy: he is accepted if he is
 * on the friend list (and plays this game), and asked back; else denied. */
void DWCi_GPGetInfoCallback_RecvBuddyRequest(void *connection, GpInfo *info) {
    struct { u8 bytes[23]; } userName;
    struct { u8 bytes[5]; } gameCodeText;
    s32 profileId;
    s32 i;
    s32 accepted;
    s32 offset;
    u32 gameCode;

    accepted = 0;
    if (info->result != 0) {
        return;
    }
    i = 0;
    if (gFriendState.control->friendCount > 0) {
        offset = 0;
        do {
            if (DWC_GetFriendDataType(FRIEND) == FRIEND_DATA_LOGIN_ID) {
                DWC_LoginIdToUserName(DWCi_GetUserData(), FRIEND, &userName);
                if (strcmp(&userName, info->userName) == 0) {
                    gpAuthBuddyRequest(connection, info->profileId);
                    DWC_SetGsProfileId(FRIEND, info->profileId);
                    DWCi_Acc_SetBuddyFlag(FRIEND, 1);
                    if (DWC_IsBuddyFriendData(FRIEND) != 0) {
                        DWCi_Acc_SetFlag4(FRIEND, 1);
                    }
                    accepted = 1;
                }
            } else if ((DWC_GetFriendDataType(FRIEND) == FRIEND_DATA_PROFILE_ID) || (DWC_GetFriendDataType(FRIEND) == FRIEND_DATA_FRIEND_KEY)) {
                gameCode = DWCi_GetUserData()->gameCode;
                OS_SNPrintf(&gameCodeText, 5, gGameCodeFormat, (u8) (gameCode >> 0x18), (s32) (u8) (gameCode >> 0x10), (s32) (u8) (gameCode >> 8), (s32) (u8) gameCode);
                s32 infoProfileId;
                infoProfileId = info->profileId;
                profileId = infoProfileId;
                if ((profileId == DWC_GetGsProfileId(DWCi_GetUserData(), FRIEND)) && (memcmp(&gameCodeText, info->userName + 9, 4) == 0)) {
                    gpAuthBuddyRequest(connection, profileId);
                    DWCi_Acc_SetBuddyFlag(FRIEND, 1);
                    if (DWC_IsBuddyFriendData(FRIEND) != 0) {
                        DWCi_Acc_SetFlag4(FRIEND, 1);
                    }
                    accepted = 1;
                }
            }
            offset += 0xC;
            i += 1;
        } while (i < gFriendState.control->friendCount);
    }
    if (accepted != 0) {
        DWCi_GPSendBuddyRequest(info->profileId);
        return;
    }
    gpDenyBuddyRequest(connection, info->profileId);
}
