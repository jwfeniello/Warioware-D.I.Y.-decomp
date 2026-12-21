#include "wwdiy/dwc_move.h"

/* The retail copies of functions of this file: calls have to name them by address. */
#define DWC_IsValidFriendData_ target_02245434
#define DWCi_Acc_IsDirty_ target_022455a4
#define NHTTPi_CleanupThreadProc_ target_02245a40
int DWC_IsValidFriendData_(const FriendData *data);
int DWCi_Acc_IsDirty_(const UserData *user);
void NHTTPi_CleanupThreadProc_(void *finished);

int DWC_IsValidFriendData(const FriendData *data)
{
    if (DWCi_Acc_GetFlag_DataType(data) != ACC_NO_DATA) {
        return 1;
    }
    return 0;
}

int DWCi_Acc_IsValidFriendData(const FriendData *data)
{
    return DWC_IsValidFriendData_(data);
}

int DWCi_Acc_IsValidLoginId(const FriendData *data)
{
    if (DWCi_Acc_GetFlag_DataType(data) == ACC_LOGIN_ID) {
        return 1;
    }
    return 0;
}

/* New user data for a player of the game `gameCode`. */
void DWC_CreateUserData(UserData *user, u32 gameCode)
{
    DWCi_Acc_CreateUserData(user, gameCode);
}

/* The twelve digits of a friend key. */
void DWC_FriendKeyToString(char *text, u64 friendKey)
{
    OS_SNPrintf(text, 13, str_012llu, friendKey);
}

/* Whether the user data has to be saved. */
int DWC_CheckDirtyFlag(const UserData *user)
{
    return DWCi_Acc_IsDirty_(user);
}

int DWCi_Acc_IsDirty(const UserData *user)
{
    if ((user->flags & USER_DATA_DIRTY) == USER_DATA_DIRTY) {
        return 1;
    }
    return 0;
}

void DWC_ClearDirtyFlag(UserData *user)
{
    DWCi_Acc_ClearDirty(user);
}

/* Ends the HTTP client in a thread of its own, which calls `finished`. */
void NHTTP_CleanupAsync(void (*finished)(void))
{
    OS_CreateThread(gNhttpCleanupThread, NHTTPi_CleanupThreadProc_, (void *)finished, gNhttpMessageBuffer, 0x800, 16);
    OS_WakeupThreadDirect(gNhttpCleanupThread);
}

void NHTTPi_CleanupThreadProc(void *finished)
{
    NHTTPi_cancelAllRequests();
    NHTTPi_destroyCommThread();
    gNhttp.free(gNhttp.stack);
    NHTTPi_exitLockReqList();
    gNhttp.started = 0;
    ((void (*)(void))finished)();
}
