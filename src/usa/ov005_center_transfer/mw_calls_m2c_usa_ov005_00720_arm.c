/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyWifiDataToSave ov005_02200088_usa_m2c
#define IsFileStartReached ov005_022015a0_usa_m2c
#define TerminatePartnerName ov005_0220137c_usa_m2c
#define IsPackedDateReached ov005_02201554_usa_m2c
#define IsPackedDateNotPassed ov005_02201664_usa_m2c
#define CheckProductSlot ov005_02201464_usa_m2c
#define IsReceivedCreationValid ov005_022013c0_usa_m2c
#define IsFileEndNotPassed ov005_022016b0_usa_m2c
#define MI_CpuCopy8 target_020956d8
#define DecodeStoreDate target_021eff84
#define ParseDateText target_021de888
#define IsDateReached target_02201504
#define IsDateNotPassed target_022015f0
#define GetReceiveBuffer target_02202904
#define GetTransferHolder target_020263b8
#define Transfer_ClearUserDataDirty target_02026438
#define Transfer_CopyUserData target_02026594
#define Transfer_CopyOwnExchangeToken target_020265b0
#define Transfer_CopyFriendRecords target_02026604
#define CheckCreationHeaderStub target_0202d8d8
#define gSaveManagerHigh target_021cad24
#define IsCreationHeaderChecksumValid target_0202d95c
#define IsCreationBodyChecksumValid target_0202d9d4
#define IsCreationHeaderValid target_0202da58
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef int s32;
typedef signed char s8;
typedef unsigned char u8;

 GetTransferHolder();
 Transfer_ClearUserDataDirty();
 Transfer_CopyUserData();
 Transfer_CopyOwnExchangeToken();
 Transfer_CopyFriendRecords();
 CheckCreationHeaderStub();
 MI_CpuCopy8();
 ParseDateText();
 DecodeStoreDate();
 IsDateReached();
 IsDateNotPassed();
/* Parts of the save record: CENTER_SAVE_USER_DATA, _OWN_FRIEND, _FRIENDS and
 * _FRIEND_NAMES. */
#define gSaveUserData target_021a2d80
#define gSaveOwnFriend target_021a2dc0
#define gSaveFriends target_021a2dcc
#define gSaveFriendNames target_021a3024
/* CenterScene.checksumWork and transferBuffer, work memory for the checks. */
#define CHECKSUM_WORK 0x4BA80
#define TRANSFER_BUFFER 0x39FB4
extern s32 gSaveUserData;
extern s32 gSaveOwnFriend;
extern s32 gSaveFriends;
extern s32 gSaveFriendNames;
extern s32 gSaveManagerHigh;
extern s32 gCenterSteps;
extern u8 *gCenterWork;
s32 IsCreationHeaderChecksumValid();
s32 IsCreationBodyChecksumValid();
s32 IsCreationHeaderValid();
s32 GetReceiveBuffer();      /* GetReceiveBuffer */

/* Takes the user data, the player's friend record and the roster from the
 * worker and puts them, with the friends' names, in the save record, to be
 * written to the card. */
void CopyWifiDataToSave(void) {
    s32 worker;

    worker = GetTransferHolder();
    Transfer_CopyUserData(worker, &CENTER_WIFI->userData);
    Transfer_CopyOwnExchangeToken(worker, &CENTER_WIFI->ownFriend);
    Transfer_CopyFriendRecords(worker, CENTER_WIFI->friends, CENTER_FRIENDS);
    Transfer_ClearUserDataDirty(worker);
    MI_CpuCopy8(&CENTER_WIFI->userData, &gSaveUserData, sizeof(TransferUserData));
    MI_CpuCopy8(&CENTER_WIFI->ownFriend, &gSaveOwnFriend, sizeof(TransferFriend));
    MI_CpuCopy8(CENTER_WIFI->friends, &gSaveFriends, sizeof(CENTER_WIFI->friends));
    MI_CpuCopy8(CENTER_WIFI->friendNames, &gSaveFriendNames, sizeof(CENTER_WIFI->friendNames));
    *((s8 *) &gSaveManagerHigh + 0xB08) = 1;   /* SaveManagerHigh.dirty */
}

/* Whether the first date in a store file's name ("TH000_000_|0000-00-00") has
 * come. */
void IsFileStartReached(s32 scene, s32 fileName) {
    s32 year;
    s32 month;
    s32 day;

    year = 0;
    month = 0;
    day = 0;
    ParseDateText(&year, &month, &day, fileName + CENTER_FILE_DATE);
    IsDateReached(scene, year, month, day);
}

/* Ends the partner's name, whatever was received, with a zero byte (taken from
 * the callback table). */
s32 TerminatePartnerName(CenterScene *scene) {
    ((u8 *) scene->partnerName)[SAVE_NAME_BYTES - 1] = (u8) *((u8 *) &gCenterSteps + 3);
    return 1;
}

/* Whether the packed date `date` (DecodeStoreDate) has come. */
void IsPackedDateReached(s32 scene, s32 date) {
    s32 year;
    s32 month;
    s32 day;

    year = 0;
    month = 0;
    day = 0;
    DecodeStoreDate(scene, &year, &month, &day, date);
    IsDateReached(scene, year, month, day);
}

/* Whether the packed date is today or still to come. */
void IsPackedDateNotPassed(s32 scene, s32 date) {
    s32 year;
    s32 month;
    s32 day;

    year = 0;
    month = 0;
    day = 0;
    DecodeStoreDate(scene, &year, &month, &day, date);
    IsDateNotPassed(scene, year, month, day);
}

/* Checks the shelf slot the partner sent: one of the 90. */
s32 CheckProductSlot(CenterScene *scene) {
    s32 slot;

    slot = scene->productSlot;
    if ((slot < 0) || (slot >= SAVE_ITEMS)) {
        scene->linkFailed = 1;
        return 0;
    }
    return 1;
}

/* Whether the creation received is sound: the version in its header and the
 * checksums of header and body. */
s32 IsReceivedCreationValid(s32 scene, s32 kind) {
    s32 buffer;
    s32 creation;
    s32 valid;

    creation = 0;
    valid = 0;
    buffer = GetReceiveBuffer(scene, kind, 0);
    switch (kind) {
    case SAVE_KIND_COMIC:
        creation = buffer;
        break;
    case SAVE_KIND_GAME:
        creation = buffer;
        break;
    case SAVE_KIND_RECORD:
        creation = buffer;
        break;
    }
    CheckCreationHeaderStub(creation);
    if (creation != 0) {
        if ((IsCreationHeaderValid(creation) != 0) && (IsCreationHeaderChecksumValid(creation, scene + CHECKSUM_WORK) != 0) && (IsCreationBodyChecksumValid(creation, scene + TRANSFER_BUFFER) != 0)) {
            valid = 1;
        } else {
            valid = 0;
        }
    }
    return valid;
}

/* Whether the second date in a store file's name
 * ("TH000_000_0000-00-00_|0000-00-00") is today or still to come. */
void IsFileEndNotPassed(s32 scene, s32 fileName) {
    s32 year;
    s32 month;
    s32 day;

    year = 0;
    month = 0;
    day = 0;
    ParseDateText(&year, &month, &day, fileName + CENTER_FILE_END_DATE);
    IsDateNotPassed(scene, year, month, day);
}
