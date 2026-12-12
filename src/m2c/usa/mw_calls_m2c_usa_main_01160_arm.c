/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Transfer_Call020221b8 main_020266b4_usa_m2c
#define Transfer_Call02021eec main_02026624_usa_m2c
#define Transfer_Call0202220c main_020266c4_usa_m2c
#define Transfer_Call02021ea0 main_02026614_usa_m2c
#define Transfer_Call02022044 main_02026664_usa_m2c
#define Transfer_Call02022258 main_020266d4_usa_m2c
#define HasSaveFieldF9C main_02026544_usa_m2c
#define Transfer_Call020223b4 main_020267e0_usa_m2c
#define Transfer_Call02021e3c main_02026604_usa_m2c
#define Transfer_Call02023c64 main_02026574_usa_m2c
#define Transfer_Call02021f44 main_02026634_usa_m2c
#define Transfer_Call02021ff4 main_02026654_usa_m2c
#define Transfer_Call02026748 main_02026738_usa_m2c
#define Transfer_Call02021ac4 main_02026534_usa_m2c
#define Transfer_Call02022294 main_020266e4_usa_m2c
#define Transfer_Call02021df4 main_020265b0_usa_m2c
#define Transfer_Call02021dd0 main_02026594_usa_m2c
#define Transfer_Call02021f9c main_02026644_usa_m2c
#define Transfer_Call020222e8 main_02026704_usa_m2c
#define Transfer_Call02022360 main_020267d0_usa_m2c
#define Transfer_Call02021ae8 main_02026584_usa_m2c
#define RequestWorkerStop target_02021ac4
#define AdvanceState target_02021ae8
#define CopyToWorkerBuffer target_02021dd0
#define CopyTransferHeader target_02021df4
#define CopySessionEntries target_02021e3c
#define ReleaseWorkerEntry target_02021ea0
#define IsNetworkEntryFlag1Set target_02021eec
#define IsNetworkEntryFlag2Set target_02021f44
#define IsNetworkEntryValid target_02021f9c
#define ProcessWorkerEntry target_02021ff4
#define FindWorkerRecordIndex target_02022044
#define LookupAndFinalize target_020221b8
#define SetUniqueEntryAndFinalize target_0202220c
#define ProcessTransferStateUpdate target_02022258
#define RequestStateChange_3149 target_02022294
#define HasPendingNetworkFlags target_020222e8
#define RequestStateChange_317C target_02022360
#define HasPendingConnectionWork target_020223b4
#define GetMappedState target_02023c64
#define SetPendingRequest target_02026748
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


 RequestWorkerStop();
 AdvanceState();
 CopyToWorkerBuffer();
 CopyTransferHeader();
 CopySessionEntries();
 ReleaseWorkerEntry();
 IsNetworkEntryFlag1Set();
 IsNetworkEntryFlag2Set();
 IsNetworkEntryValid();
 ProcessWorkerEntry();
 FindWorkerRecordIndex();
 LookupAndFinalize();
 SetUniqueEntryAndFinalize();
 ProcessTransferStateUpdate();
 RequestStateChange_3149();
 HasPendingNetworkFlags();
 RequestStateChange_317C();
 HasPendingConnectionWork();
 GetMappedState();
 SetPendingRequest();

void Transfer_Call020221b8(s32 *arg0) {
    LookupAndFinalize(*arg0);
}

void Transfer_Call02021eec(s32 *arg0) {
    IsNetworkEntryFlag1Set(*arg0);
}

void Transfer_Call0202220c(s32 *arg0) {
    SetUniqueEntryAndFinalize(*arg0);
}

void Transfer_Call02021ea0(s32 *arg0) {
    ReleaseWorkerEntry(*arg0);
}

void Transfer_Call02022044(s32 *arg0) {
    FindWorkerRecordIndex(*arg0);
}

void Transfer_Call02022258(s32 *arg0) {
    ProcessTransferStateUpdate(*arg0);
}

s32 HasSaveFieldF9C(void **arg0) {
    if (M2C_FIELD(*arg0, s32 *, 0xF9C) != 0) {
        return 1;
    }
    return 0;
}

void Transfer_Call020223b4(s32 *arg0) {
    HasPendingConnectionWork(*arg0);
}

void Transfer_Call02021e3c(s32 *arg0) {
    CopySessionEntries(*arg0);
}

void Transfer_Call02023c64(s32 *arg0) {
    GetMappedState(*arg0);
}

void Transfer_Call02021f44(s32 *arg0) {
    IsNetworkEntryFlag2Set(*arg0);
}

void Transfer_Call02021ff4(s32 *arg0) {
    ProcessWorkerEntry(*arg0);
}

void Transfer_Call02026748(void **arg0) {
    SetPendingRequest(*arg0);
}

void Transfer_Call02021ac4(s32 *arg0) {
    RequestWorkerStop(*arg0);
}

void Transfer_Call02022294(s32 *arg0) {
    RequestStateChange_3149(*arg0);
}

void Transfer_Call02021df4(s32 *arg0) {
    CopyTransferHeader(*arg0);
}

void Transfer_Call02021dd0(s32 *arg0) {
    CopyToWorkerBuffer(*arg0);
}

void Transfer_Call02021f9c(s32 *arg0) {
    IsNetworkEntryValid(*arg0);
}

void Transfer_Call020222e8(s32 *arg0) {
    HasPendingNetworkFlags(*arg0);
}

void Transfer_Call02022360(s32 *arg0) {
    RequestStateChange_317C(*arg0);
}

void Transfer_Call02021ae8(s32 *arg0) {
    AdvanceState(*arg0);
}

