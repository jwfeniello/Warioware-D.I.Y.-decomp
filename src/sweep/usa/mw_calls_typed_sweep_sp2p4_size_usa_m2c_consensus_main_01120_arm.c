/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartNetworkRequestIfReady_02025b18 main_02025b18_usa_m2c_consensus_sweep_sp2p4_byte_s
#define StartNetworkRequest7Args main_02025c24_usa_m2c_consensus_sweep_sp2p4_natural_s
#define StartNetworkRequest6Args main_02025c9c_usa_m2c_consensus_sweep_sp2p4_natural_s
#define CheckNetworkRequestReady target_02025d0c
#define CheckAndResetState target_02025d84
#define StartNetworkRequest_0224af44 target_0224af44
#define StartNetworkRequest_0224b010 target_0224b010
#define StoreTransferResult target_02026090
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
s32 CheckNetworkRequestReady(void *);
s32 CheckAndResetState(void *, s32);
u32 StartNetworkRequest_0224af44(s32, s32, s32, s32, s32, s32, s32);
u32 StartNetworkRequest_0224b010(s32, s32, s32, void *, s32, s32);
void StoreTransferResult(s32, void **, void *);

s32 StartNetworkRequestIfReady_02025b18(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (CheckNetworkRequestReady(arg0) == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0x1028) = arg2;
    M2C_FIELD(arg0, s32 *, 0x102C) = arg3;
    M2C_FIELD(arg0, s8 *, 0x1034) = 0;
    M2C_FIELD(arg0, s32 *, 0x1038) = arg4;
    M2C_FIELD(arg0, s32 *, 0x103C) = arg5;
    M2C_FIELD(arg0, s32 *, 0xFF0) = 3;
    M2C_FIELD(arg0, s32 *, 0xFF8) = (s32) M2C_FIELD(arg0, s32 *, 0xF74);
    return CheckAndResetState(arg0, (s32) StartNetworkRequest_0224af44(arg1, (s32) (((void *)arg0) + 0x1028), 1, (s32) (((void *)arg0) + 0x102C), 1, (s32) StoreTransferResult, (s32) arg0));
}

s32 StartNetworkRequest7Args(void *arg0, s32 arg1, void *arg2, s32 arg3, void *arg4, s32 arg5, void *arg6, void **arg7, s32 arg8, void *arg9) {
    if (CheckNetworkRequestReady(arg0) == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0xFF0) = 1;
    M2C_FIELD(arg0, s32 *, 0xFF8) = (s32) M2C_FIELD(arg0, s32 *, 0xF74);
    return CheckAndResetState(arg0, (s32) StartNetworkRequest_0224af44(arg1, (s32) arg2, arg3, (s32) arg4, arg5, (s32) arg6, (s32) arg7));
}

s32 StartNetworkRequest6Args(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    if (CheckNetworkRequestReady(arg0) == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0xFF0) = 1;
    M2C_FIELD(arg0, s32 *, 0xFF8) = (s32) M2C_FIELD(arg0, s32 *, 0xF74);
    return CheckAndResetState(arg0, (s32) StartNetworkRequest_0224b010(arg1, arg2, arg3, (void *) arg4, arg5, arg6));
}

