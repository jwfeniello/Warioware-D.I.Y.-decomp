/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Transfer_LookupAndFinalize main_020266b4_usa_m2c
#define Transfer_IsNetworkEntryFlag1Set main_02026624_usa_m2c
#define Transfer_SetUniqueEntryAndFinalize main_020266c4_usa_m2c
#define Transfer_ReleaseWorkerEntry main_02026614_usa_m2c
#define Transfer_FindFriendIndex main_02026664_usa_m2c
#define Transfer_ProcessStateUpdate main_020266d4_usa_m2c
#define HasSaveFieldF9C main_02026544_usa_m2c
#define Transfer_HasPendingConnectionWork main_020267e0_usa_m2c
#define Transfer_CopyFriendRecords main_02026604_usa_m2c
#define Transfer_GetHeadEventGroup main_02026574_usa_m2c
#define Transfer_IsNetworkEntryFlag2Set main_02026634_usa_m2c
#define Transfer_ProcessWorkerEntry main_02026654_usa_m2c
#define Transfer_SetPendingRequest main_02026738_usa_m2c
#define Transfer_Call02021ac4 main_02026534_usa_m2c
#define Transfer_RequestOperationBEnabled main_020266e4_usa_m2c
#define Transfer_CopyHeader main_020265b0_usa_m2c
#define Transfer_CopyToWorkerBuffer main_02026594_usa_m2c
#define Transfer_IsFriendRecordValid main_02026644_usa_m2c
#define Transfer_HasPendingNetworkFlags main_02026704_usa_m2c
#define Transfer_RequestOperationCEnabled main_020267d0_usa_m2c
#define Transfer_AnswerEvent main_02026584_usa_m2c
#define RequestWorkerStop target_02021ac4
#define AnswerTransferEvent target_02021ae8
#define CopyToWorkerBuffer target_02021dd0
#define CopyTransferHeader target_02021df4
#define CopyFriendRecords target_02021e3c
#define ReleaseWorkerEntry target_02021ea0
#define IsNetworkEntryFlag1Set target_02021eec
#define IsNetworkEntryFlag2Set target_02021f44
#define IsFriendRecordValid target_02021f9c
#define ProcessWorkerEntry target_02021ff4
#define FindFriendIndex target_02022044
#define LookupAndFinalize target_020221b8
#define SetUniqueEntryAndFinalize target_0202220c
#define ProcessTransferStateUpdate target_02022258
#define RequestOperationBEnabled target_02022294
#define HasPendingNetworkFlags target_020222e8
#define RequestOperationCEnabled target_02022360
#define HasPendingConnectionWork target_020223b4
#define GetHeadEventGroup target_02023c64
#define SetPendingRequest target_02026748
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 RequestWorkerStop();
 AnswerTransferEvent();
 CopyToWorkerBuffer();
 CopyTransferHeader();
 CopyFriendRecords();
 ReleaseWorkerEntry();
 IsNetworkEntryFlag1Set();
 IsNetworkEntryFlag2Set();
 IsFriendRecordValid();
 ProcessWorkerEntry();
 FindFriendIndex();
 LookupAndFinalize();
 SetUniqueEntryAndFinalize();
 ProcessTransferStateUpdate();
 RequestOperationBEnabled();
 HasPendingNetworkFlags();
 RequestOperationCEnabled();
 HasPendingConnectionWork();
 GetHeadEventGroup();
 SetPendingRequest();

void Transfer_LookupAndFinalize(s32 *arg0) {
    LookupAndFinalize(*arg0);
}

void Transfer_IsNetworkEntryFlag1Set(s32 *arg0) {
    IsNetworkEntryFlag1Set(*arg0);
}

void Transfer_SetUniqueEntryAndFinalize(s32 *arg0) {
    SetUniqueEntryAndFinalize(*arg0);
}

void Transfer_ReleaseWorkerEntry(s32 *arg0) {
    ReleaseWorkerEntry(*arg0);
}

void Transfer_FindFriendIndex(s32 *arg0) {
    FindFriendIndex(*arg0);
}

void Transfer_ProcessStateUpdate(s32 *arg0) {
    ProcessTransferStateUpdate(*arg0);
}

s32 HasSaveFieldF9C(void **arg0) {
    if (M2C_FIELD(*arg0, s32 *, 0xF9C) != 0) {
        return 1;
    }
    return 0;
}

void Transfer_HasPendingConnectionWork(s32 *arg0) {
    HasPendingConnectionWork(*arg0);
}

void Transfer_CopyFriendRecords(s32 *arg0) {
    CopyFriendRecords(*arg0);
}

void Transfer_GetHeadEventGroup(s32 *arg0) {
    GetHeadEventGroup(*arg0);
}

void Transfer_IsNetworkEntryFlag2Set(s32 *arg0) {
    IsNetworkEntryFlag2Set(*arg0);
}

void Transfer_ProcessWorkerEntry(s32 *arg0) {
    ProcessWorkerEntry(*arg0);
}

void Transfer_SetPendingRequest(void **arg0) {
    SetPendingRequest(*arg0);
}

void Transfer_Call02021ac4(s32 *arg0) {
    RequestWorkerStop(*arg0);
}

void Transfer_RequestOperationBEnabled(s32 *arg0) {
    RequestOperationBEnabled(*arg0);
}

void Transfer_CopyHeader(s32 *arg0) {
    CopyTransferHeader(*arg0);
}

void Transfer_CopyToWorkerBuffer(s32 *arg0) {
    CopyToWorkerBuffer(*arg0);
}

void Transfer_IsFriendRecordValid(s32 *arg0) {
    IsFriendRecordValid(*arg0);
}

void Transfer_HasPendingNetworkFlags(s32 *arg0) {
    HasPendingNetworkFlags(*arg0);
}

void Transfer_RequestOperationCEnabled(s32 *arg0) {
    RequestOperationCEnabled(*arg0);
}

void Transfer_AnswerEvent(s32 *arg0) {
    AnswerTransferEvent(*arg0);
}

