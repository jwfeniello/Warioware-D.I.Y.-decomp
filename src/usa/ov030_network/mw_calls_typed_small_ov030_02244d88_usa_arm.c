/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_Acc_GetPlayerId ov030_02244d88_usa_call
#define DWCi_Acc_GetGsProfileId ov030_02244da4_usa_call
#define DWCi_Acc_SetUserId ov030_02244dac_usa_call
#define DWCi_Acc_SetPlayerId ov030_02244dd4_usa_call
#define DWCi_Acc_SetFriendKey ov030_02244ddc_usa_call
#define DWCi_Acc_SetGsProfileId ov030_02244de4_usa
#define DWCi_Acc_GetFlags ov030_02244dec_usa_body
#define DWCi_Acc_GetFlag_DataType ov030_02244e00_usa_call
#define DWCi_Acc_SetFlag_DataType ov030_02244f00_usa_call
#define DWC_ClearBuddyFlagFriendData ov030_02244f50_usa_call
#define DWCi_Acc_SetBuddyFlag ov030_02244f70_usa_call
#define DWCi_Acc_SetFlag4 ov030_02244fa0_usa_call
#define DWCi_Acc_SetFlag5 ov030_02244fd0_usa_call
#define DWCi_Acc_ClearDirty ov030_022455c8_usa_call
#define DWC_CreateFriendKeyToken ov030_022456c8_usa_call
#define DWC_SetGsProfileId ov030_02245758_usa_call
#define DWC_ReportUserData ov030_02245910_usa_call
#define NHTTP_AddHeaderField ov030_02245cac_usa_call
#define NHTTP_AddPostDataAscii ov030_02245cd0_usa_call
#define NHTTP_SetRootCA ov030_02245d44_usa_body
#define NHTTPi_initLockReqList ov030_02245f50_usa_call
#define NHTTPi_exitLockReqList ov030_02245f68_usa_call
#define NHTTPi_destroyCommThread ov030_0224600c_usa_call
#define NHTTPi_RecvBufN ov030_0224647c_usa_call
#define DWCi_Acc_SetFlags target_02244ee8
#define MI_CpuFill8 target_0209561c
#define DWC_ReportFriendData target_02245888
#define NHTTPi_addHdrList target_02245a7c
#define DWCi_Acc_SetMaskBits target_02244d3c
#define MATHi_CRC32InitTableRev target_020a62bc
#define MATH_CalcCRC32 target_020a6388
#define NHTTPi_strlen target_02247280
#define NHTTPi_checkTagPost target_02245c0c
#define OS_InitMutex target_02093bcc
#define gNhttpMutex target_02256134
#define gNhttpQuit target_02255860
#define NHTTPi_kickCommThread target_02246050
#define OS_JoinThread target_020933e0
#define gNhttpThread target_0225616c
#define NHTTPi_isRecvBufFull target_02246440
#define NHTTPi_SocRecv target_02247158
/* NAMES END */
#include "wwdiy/dwc_move.h"

/* The retail copies of functions of this file: calls have to name them by address. */
#define DWCi_Acc_GetFlags_ target_02244dec
#define DWCi_Acc_SetFlag_DataType_ target_02244f00
#define DWCi_Acc_SetFriendKey_ target_02244ddc
#define DWCi_Acc_SetGsProfileId_ target_02244de4
int DWCi_Acc_GetFlags_(const FriendData *data);
void DWCi_Acc_SetFlag_DataType_(FriendData *data, int type);
void DWCi_Acc_SetFriendKey_(FriendData *data, u64 friendKey);
void DWCi_Acc_SetGsProfileId_(FriendData *data, u32 profileId);

/* The parts of a friend's data. A login ID is a 43-bit user ID (its low part
 * in `low`, the rest in bits 0-10 of `flags`) and a player ID in `high`. */
u32 DWCi_Acc_GetPlayerId(const FriendData *data)
{
    return data->high;
}

u32 DWCi_Acc_GetGsProfileId(const FriendData *data)
{
    return data->low;
}

void DWCi_Acc_SetUserId(FriendData *data, u64 userId)
{
    DWCi_Acc_SetMaskBits(&data->flags, (u32)(userId >> 32), 0, ACC_USER_ID_HIGH_MASK);
    data->low = (u32)userId;
}

void DWCi_Acc_SetPlayerId(FriendData *data, u32 playerId)
{
    data->high = playerId;
}

void DWCi_Acc_SetFriendKey(FriendData *data, u64 friendKey)
{
    data->low = (u32)friendKey;
    data->high = (u32)(friendKey >> 32);
}

void DWCi_Acc_SetGsProfileId(FriendData *data, u32 profileId)
{
    data->low = profileId;
}

int DWCi_Acc_GetFlags(const FriendData *data)
{
    return (data->flags >> ACC_FLAGS_SHIFT) & ACC_FLAGS_MASK;
}

/* enum AccDataType */
int DWCi_Acc_GetFlag_DataType(const FriendData *data)
{
    return DWCi_Acc_GetFlags_(data) & ACC_TYPE_MASK;
}

void DWCi_Acc_SetFlag_DataType(FriendData *data, int type)
{
    int flags;

    flags = DWCi_Acc_GetFlags_(data);
    DWCi_Acc_SetFlags(data, (flags & ~ACC_TYPE_MASK) | type);
}

/* The friend is no buddy any more. */
void DWC_ClearBuddyFlagFriendData(FriendData *data)
{
    DWCi_Acc_SetFlags(data, DWCi_Acc_GetFlags_(data) & ~(ACC_IS_BUDDY | ACC_BUDDY_FLAG | ACC_FLAG_4 | ACC_FLAG_5));
}

void DWCi_Acc_SetBuddyFlag(FriendData *data, int on)
{
    int flags;

    if (on != 0)
        flags = DWCi_Acc_GetFlags_(data) | ACC_BUDDY_FLAG;
    else
        flags = DWCi_Acc_GetFlags_(data) & ~ACC_BUDDY_FLAG;
    DWCi_Acc_SetFlags(data, flags);
}

void DWCi_Acc_SetFlag4(FriendData *data, int on)
{
    int flags;

    if (on != 0)
        flags = DWCi_Acc_GetFlags_(data) | ACC_FLAG_4;
    else
        flags = DWCi_Acc_GetFlags_(data) & ~ACC_FLAG_4;
    DWCi_Acc_SetFlags(data, flags);
}

void DWCi_Acc_SetFlag5(FriendData *data, int on)
{
    int flags;

    if (on != 0)
        flags = DWCi_Acc_GetFlags_(data) | ACC_FLAG_5;
    else
        flags = DWCi_Acc_GetFlags_(data) & ~ACC_FLAG_5;
    DWCi_Acc_SetFlags(data, flags);
}

/* The user data has been saved: renews its checksum. */
void DWCi_Acc_ClearDirty(UserData *user)
{
    u8 table[0x400];

    user->flags &= ~USER_DATA_DIRTY;
    MATHi_CRC32InitTableRev(table, 0xEDB88320);
    user->crc = MATH_CalcCRC32(table, user, sizeof(UserData) - 4);
}

/* Makes friend data from a friend key that was typed in. */
void DWC_CreateFriendKeyToken(FriendData *data, u64 friendKey)
{
    MI_CpuFill8(data, 0, sizeof(FriendData));
    DWCi_Acc_SetFriendKey_(data, friendKey);
    DWCi_Acc_SetFlag_DataType_(data, ACC_FRIEND_KEY);
}

/* Makes friend data from a profile ID. */
void DWC_SetGsProfileId(FriendData *data, u32 profileId)
{
    MI_CpuFill8(data, 0, sizeof(FriendData));
    DWCi_Acc_SetGsProfileId_(data, profileId);
    DWCi_Acc_SetFlag_DataType_(data, ACC_PROFILE_ID);
}

/* Debug output of both login IDs. */
void DWC_ReportUserData(const UserData *user)
{
    DWC_ReportFriendData(user, &user->tempLogin);
    DWC_ReportFriendData(user, &user->login);
}

/* NHTTP, the HTTP client. The functions return 0 when they fail, and a
 * request cannot be changed any more once it is sent. */
int NHTTP_AddHeaderField(HttpRequest *request, const char *label, const char *value)
{
    if (request->sent != 0)
        return 0;
    return NHTTPi_addHdrList(&request->headers, (char *)label, (char *)value, sizeof(HttpField));
}

/* Adds a value to a post; it must not contain the boundary text. */
int NHTTP_AddPostDataAscii(HttpRequest *request, const char *label, const char *value)
{
    int added;
    int length;

    added = 0;
    if (request->sent != 0)
        return 0;
    length = NHTTPi_strlen(value);
    if (NHTTPi_checkTagPost(request, value, length) != 0) {
        added = NHTTPi_addHdrList(&request->posts, (char *)label, (char *)value, sizeof(HttpField));
        if (added != 0)
            request->posts->prev->length = length;
    }
    return added;
}

/* The root certificates that the server's one is checked against. */
int NHTTP_SetRootCA(HttpRequest *request, const void *list, int count)
{
    if (request->sent != 0)
        return 0;
    request->rootCa = (void *)list;
    request->rootCaCount = count;
    return 1;
}

int NHTTPi_initLockReqList(void)
{
    OS_InitMutex(gNhttpMutex);
    return 1;
}

void NHTTPi_exitLockReqList(void)
{
}

/* Lets the thread run out and waits for that. */
void NHTTPi_destroyCommThread(void)
{
    gNhttpQuit = 1;
    NHTTPi_kickCommThread();
    OS_JoinThread(gNhttpThread);
}

/* Receives up to `size` bytes into the response's buffer at `position`. */
int NHTTPi_RecvBufN(HttpRequest *request, int socket, u32 position, int size, int flags)
{
    HttpResponse *response;
    int room;

    response = request->response;
    if (NHTTPi_isRecvBufFull(response, position))
        return NHTTP_SOCKET_BUFFER_FULL;
    room = response->bufferSize - position;
    if (size <= room)
        room = size;
    return NHTTPi_SocRecv(request, socket, response->buffer + position, room, flags);
}
