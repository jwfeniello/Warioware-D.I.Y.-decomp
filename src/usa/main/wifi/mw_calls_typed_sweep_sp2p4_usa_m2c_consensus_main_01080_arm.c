/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartNetworkRequestIfReadyB main_02025878_usa_m2c_consensus_sweep_sp2p4_natural
#define StartNetworkRequestIfReadyC main_020258d0_usa_m2c_consensus_sweep_sp2p4_natural
#define StartNetworkRequest main_02025928_usa_m2c_consensus_sweep_sp2p4_natural
#define CheckNetworkRequestReady target_02025d0c
#define CheckAndResetState target_02025d84
#define StartNetworkRequest_0224aa44 target_0224aa44
#define StartNetworkRequest_0224aaf0 target_0224aaf0
#define StartNetworkRequest_0224ab8c target_0224ab8c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 CheckNetworkRequestReady(void *);
s32 CheckAndResetState(void *, s32);
s32 StartNetworkRequest_0224aa44(s32, s32, s32, s32);
s32 StartNetworkRequest_0224aaf0(s32, s32);
s32 StartNetworkRequest_0224ab8c(s32, s32, s32, s32);

s32 StartNetworkRequestIfReadyB(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (CheckNetworkRequestReady(arg0) == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0xFF0) = 1;
    M2C_FIELD(arg0, s32 *, 0xFF8) = (s32) M2C_FIELD(arg0, s32 *, 0xF74);
    return CheckAndResetState(arg0, StartNetworkRequest_0224aa44(arg1, arg2, arg3, arg4));
}

s32 StartNetworkRequestIfReadyC(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (CheckNetworkRequestReady(arg0) == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0xFF0) = 1;
    M2C_FIELD(arg0, s32 *, 0xFF8) = (s32) M2C_FIELD(arg0, s32 *, 0xF74);
    return CheckAndResetState(arg0, StartNetworkRequest_0224ab8c(arg1, arg2, arg3, arg4));
}

s32 StartNetworkRequest(void *arg0, s32 arg1, s32 arg2) {
    if (CheckNetworkRequestReady(arg0) == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0xFF0) = 1;
    M2C_FIELD(arg0, s32 *, 0xFF8) = (s32) M2C_FIELD(arg0, s32 *, 0xF74);
    return CheckAndResetState(arg0, StartNetworkRequest_0224aaf0(arg1, arg2));
}

