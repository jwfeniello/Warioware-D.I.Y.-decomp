/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_LoginAsync ov030_02218400_usa_m2c
#define DWCi_GetLoginTicket ov030_02218e24_usa_m2c
#define DWCi_GT2PingCallback ov030_02218334_usa_m2c
#define DWCi_GT2ReceivedCallback ov030_02217fc0_usa_m2c
#define DWCi_GetProfileIDFromList ov030_022196bc_usa_m2c
#define DWCi_GPRecvBuddyRequestCallback ov030_022195bc_usa_m2c
#define DWCi_RemoteAuthCallback ov030_022187cc_usa_m2c
#define DWCi_LoginInit ov030_0221837c_usa_m2c
#define DWCi_GT2SocketErrorCallback ov030_02218340_usa_m2c
#define gLoginState target_022529fc
#define gFriendState target_02252a08
#define gDwcControl target_02252874
#define gpGetInfo target_0205d740
#define MI_CpuFill8 target_0209561c
#define DWCi_SetError target_02215b6c
#define DWCi_GPConnectCallback target_02218694
#define DWCi_GPConnect target_022187e4
#define DWCi_RemoteLogin target_02218880
#define DWCi_RecvCallback target_0222203c
#define DWCi_PingCallback target_02222078
#define DWCi_GetUserData target_02218530
#define DWCi_CheckLogin target_02218df8
#define gpGetLoginTicket target_0205e1a4
#define DWC_GetGsProfileId target_02245634
#define DWCi_GPGetInfoCallback_RecvBuddyRequest target_0221a324
/* NAMES END */
#include "wwdiy/dwc_core.h"

/* Functions of this file are called by address: the check against the
 * retail code needs it. */
#define Call_DWCi_RemoteAuthCallback target_022187cc

typedef struct LoginState {    /* statics of dwc_login */
    u32 unused_00;
    LoginControl *control;
} LoginState;

void gpGetInfo();
void target_0206c9dc();        /* gt2GetSocketSOCKET */
void MI_CpuFill8();
void DWCi_SetError();
void DWCi_GPConnectCallback();
void DWCi_GPConnect();
void DWCi_RemoteLogin();
void DWCi_RecvCallback();
void DWCi_PingCallback();
extern LoginState gLoginState;
extern FriendState gFriendState;
extern DwcMainState gDwcControl;
extern s32 DWCi_GetUserData();
extern s32 DWCi_CheckLogin();
s32 target_020501f4();         /* GOAGetLastError */
s32 gpGetLoginTicket();
s32 DWC_GetGsProfileId();
void Call_DWCi_RemoteAuthCallback();
void DWCi_GPGetInfoCallback_RecvBuddyRequest();

/* Begins to log in: first at Nintendo's authentication server. */
void DWCi_LoginAsync(void) {
    DWCi_RemoteLogin(Call_DWCi_RemoteAuthCallback, 0);
    gLoginState.control->state = 1;
    gLoginState.control->connectFlag = 0;
}

/* Copies the ticket that GameSpy's other services take as a proof of the
 * login; returns 1 if there is one. */
s32 DWCi_GetLoginTicket(char *ticket) {
    if (DWCi_CheckLogin() == 0) {
        return 0;
    }
    if (gpGetLoginTicket(gLoginState.control->gpConnection, ticket) == 0) {
        return 1;
    }
    return 0;
}

void DWCi_GT2PingCallback(void) {
    DWCi_PingCallback();
}

void DWCi_GT2ReceivedCallback(void) {
    DWCi_RecvCallback();
}

/* The GameSpy profile id of a friend in the list, 0 if it is not known. */
s32 DWCi_GetProfileIDFromList(s32 index) {
    s32 profileId;
    DwcFriendData *friends;

    friends = gFriendState.control->friends;
    if (friends == 0) {
        return 0;
    }
    profileId = DWC_GetGsProfileId(DWCi_GetUserData(), &friends[index]);
    if ((profileId != 0) && (profileId != -1)) {
        return profileId;
    }
    return 0;
}

/* Somebody wants to be a buddy: asks for his profile to see if he is on the
 * friend list. */
void DWCi_GPRecvBuddyRequestCallback(void *connection, s32 *profileId) {
    if (gFriendState.control->friends == 0) {
        return;
    }
    gpGetInfo(connection, *profileId, 0, 0, DWCi_GPGetInfoCallback_RecvBuddyRequest, 0);
}

/* Nintendo's server accepted the login: now connects to GameSpy with what
 * it gave. */
void DWCi_RemoteAuthCallback(const char *authToken, const char *partnerChallenge) {
    DWCi_GPConnect(authToken, partnerChallenge, DWCi_GPConnectCallback, 2);
}

/* Sets up the control block of the login. */
void DWCi_LoginInit(LoginControl *control, DwcUserData *userData, void **gpConnection, s32 productId,
                    u32 gameCode, const u16 *playerName, void *callback, void *param) {
    gLoginState.control = control;
    MI_CpuFill8(control, 0, sizeof(LoginControl));
    gLoginState.control->gpConnection = gpConnection;
    gLoginState.control->state = 0;
    gLoginState.control->productId = productId;
    gLoginState.control->gameCode = gameCode;
    gLoginState.control->playerName = playerName;
    gLoginState.control->callback = callback;
    gLoginState.control->param = param;
    gLoginState.control->userData = userData;
}

/* The socket of the peer to peer connections failed: a fatal error. */
void DWCi_GT2SocketErrorCallback(void) {
    target_0206c9dc();
    gDwcControl.lastSocketError = target_020501f4();
    DWCi_SetError(DWC_ERROR_FATAL, 0xFFFE8515);       /* -97003 */
    gDwcControl.control->gt2Socket = 0;
}
