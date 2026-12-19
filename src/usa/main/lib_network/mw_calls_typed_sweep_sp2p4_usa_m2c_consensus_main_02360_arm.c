/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CanReceiveOnSocket target_02050380
#define ghiRedirectConnection target_02057dc8
#define ghiHandleStatus target_02059da4
#define ghiDoSocketInit target_0205be6c
#define ghiDoHostLookup target_0205bf04
#define ghiDoLookupPending target_0205bfe0
#define ghiDoConnecting target_0205c05c
#define ghiDoSecuringSession target_0205c2c4
#define ghiDoSendingRequest target_0205c430
#define ghiDoPosting target_0205c708
#define ghiDoWaiting target_0205c7e8
#define ghiDoReceivingStatus target_0205c994
#define ReceiveHeaders target_0205ce00
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 CanReceiveOnSocket(s32);
s32 target_02057bc0(void *);
void target_02057464(void *);
void ghiRedirectConnection(void *);
void ghiHandleStatus(void *);
void ghiDoSocketInit(void *);
void ghiDoHostLookup(void *);
void ghiDoLookupPending(void *);
void ghiDoConnecting(void *);
void ghiDoSecuringSession(void *);
void ghiDoSendingRequest(void *);
void ghiDoPosting(void *);
void ghiDoWaiting(void *);
void ghiDoReceivingStatus(void *);
void ReceiveHeaders(void *);
void target_0205d320(void *);

s32 main_02059e60_usa_m2c_consensus_sweep_sp2p4_natural(void *arg0) {
    s32 temp_r5;

    if (M2C_FIELD(arg0, s32 *, 0x150) != 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0x150) = 1;
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
        ghiDoSocketInit(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 1) {
        ghiDoHostLookup(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 2) {
        ghiDoLookupPending(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 3) {
        ghiDoConnecting(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 4) {
        ghiDoSecuringSession(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 5) {
        ghiDoSendingRequest(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 6) {
        ghiDoPosting(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 7) {
        ghiDoWaiting(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 8) {
        ghiDoReceivingStatus(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 9) {
        ReceiveHeaders(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x10) == 0xA) {
        target_0205d320(arg0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x12C) != 0) {
        ghiRedirectConnection(arg0);
    }
    temp_r5 = M2C_FIELD(arg0, s32 *, 0x120);
    if ((M2C_FIELD(arg0, s32 *, 0x3C) == 0x12) && (temp_r5 == 0)) {
        if (CanReceiveOnSocket(M2C_FIELD(arg0, s32 *, 0x4C)) == 0) {
            M2C_FIELD(arg0, s32 *, 0x120) = 1;
        }
    }
    if (M2C_FIELD(arg0, s32 *, 0x120) == 0) {
        M2C_FIELD(arg0, s32 *, 0x150) = 0;
    } else {
        ghiHandleStatus(arg0);
        target_02057464(arg0);
        target_02057bc0(arg0);
    }
    return temp_r5;
}

