/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_GPGetInfoCallback_RecvBuddyRequest ov030_0221a324_usa_optimizer_match
#define gFriendState target_02252a08
#define DWC_GetFriendDataType target_02244edc
#define DWCi_GetUserData target_02218530
#define gpAuthBuddyRequest target_0205d9e0
#define DWCi_Acc_SetBuddyFlag target_02244f70
#define DWCi_Acc_SetFlag4 target_02244fa0
#define DWC_IsBuddyFriendData target_02244e10
#define gpDenyBuddyRequest target_0205da30
#define OS_SNPrintf target_02092cfc
#define DWC_SetGsProfileId target_02245758
#define DWC_LoginIdToUserName target_0224578c
#define gGameCodeFormat target_02250840
#define memcmp target_020a8d1c
#define strcmp target_020ab570
#define DWCi_GPSendBuddyRequest target_02219f1c
#define DWC_GetGsProfileId target_02245634
/* NAMES END */
#include "wwdiy/dwc_core.h"

void gpAuthBuddyRequest();
void gpDenyBuddyRequest();
void OS_SNPrintf();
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
