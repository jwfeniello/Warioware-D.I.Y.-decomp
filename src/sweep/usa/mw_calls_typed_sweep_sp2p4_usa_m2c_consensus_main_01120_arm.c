/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartNetworkRequestIfReady main_02025980_usa_m2c_consensus_sweep_sp2p4_natural
#define StartNetworkRequestWithCallback main_020259e0_usa_m2c_consensus_sweep_sp2p4_natural
#define StartNamedNetworkTransfer main_02025a54_usa_m2c_consensus_sweep_sp2p4_byte
#define OpenNamedNetworkTransferIfReady main_02025ac0_usa_m2c_consensus_sweep_sp2p4_natural
#define StartNetworkTransfer main_02025bb8_usa_m2c_consensus_sweep_sp2p4_natural
#define CheckNetworkRequestReady target_02025d0c
#define CheckAndResetState target_02025d84
#define OpenNamedNetworkTransfer target_0224ad2c
#define StartNetworkRequest_0224ae98 target_0224ae98
#define OpenNetworkTransfer target_0224ac38
#define CopyResultValues target_02025fe8
#define CopyBufferChecked target_020260d4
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020c0b24;
s32 CheckNetworkRequestReady(void *);
s32 CheckAndResetState(void *, s32);
s32 OpenNetworkTransfer(s32, s32, s32, s32, s32);
s32 OpenNamedNetworkTransfer(s32, s32, M2C_UNK *, void *);
u32 StartNetworkRequest_0224ae98(s32, s32, s32, s32, s32);
void CopyResultValues(s32, void *);
void CopyBufferChecked(s32, s32, void *);

s32 StartNetworkRequestIfReady(void *arg0, s32 arg1, s32 *arg2, s32 arg3, void *arg4, s32 arg5, void *arg6) {
    if (CheckNetworkRequestReady(arg0) == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0xFF0) = 1;
    M2C_FIELD(arg0, s32 *, 0xFF8) = (s32) M2C_FIELD(arg0, s32 *, 0xF74);
    return CheckAndResetState(arg0, (s32) StartNetworkRequest_0224ae98(arg1, (s32) arg2, arg3, (s32) arg4, arg5));
}

s32 StartNetworkRequestWithCallback(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (CheckNetworkRequestReady(arg0) == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0xFFC) = arg2;
    M2C_FIELD(arg0, s32 *, 0x1000) = arg3;
    M2C_FIELD(arg0, s32 *, 0x1004) = arg4;
    M2C_FIELD(arg0, s32 *, 0xFF0) = 1;
    M2C_FIELD(arg0, s32 *, 0xFF8) = (s32) M2C_FIELD(arg0, s32 *, 0xF74);
    return CheckAndResetState(arg0, (s32) StartNetworkRequest_0224ae98(arg1, (s32) &target_020c0b24, 1, (s32) CopyResultValues, (s32) arg0));
}

s32 StartNamedNetworkTransfer(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    if (CheckNetworkRequestReady(arg0) == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0x1008) = arg1;
    M2C_FIELD(arg0, s32 *, 0x100C) = arg2;
    M2C_FIELD(arg0, s32 *, 0x1010) = arg3;
    M2C_FIELD(arg0, s32 *, 0xFF0) = 2;
    M2C_FIELD(arg0, s32 *, 0xFF8) = (s32) M2C_FIELD(arg0, s32 *, 0xF74);
    return CheckAndResetState(arg0, OpenNamedNetworkTransfer(arg4, arg5, (s32 *) arg6, ((void *)arg0) + 0x1014));
}

s32 OpenNamedNetworkTransferIfReady(void *arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4) {
    if (CheckNetworkRequestReady(arg0) == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0xFF0) = 1;
    M2C_FIELD(arg0, s32 *, 0xFF8) = (s32) M2C_FIELD(arg0, s32 *, 0xF74);
    return CheckAndResetState(arg0, OpenNamedNetworkTransfer(arg1, arg2, (s32 *) arg3, arg4));
}

s32 StartNetworkTransfer(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (CheckNetworkRequestReady(arg0) == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0x1030) = arg1;
    M2C_FIELD(arg0, s32 *, 0x1038) = arg2;
    M2C_FIELD(arg0, s32 *, 0x103C) = arg3;
    M2C_FIELD(arg0, s32 *, 0xFF0) = 1;
    M2C_FIELD(arg0, s32 *, 0xFF8) = (s32) M2C_FIELD(arg0, s32 *, 0xF74);
    return CheckAndResetState(arg0, OpenNetworkTransfer(M2C_FIELD(arg0, s32 *, 0x1030), M2C_FIELD(arg0, s32 *, 0x103C), 1, (s32) CopyBufferChecked, (s32) arg0));
}

