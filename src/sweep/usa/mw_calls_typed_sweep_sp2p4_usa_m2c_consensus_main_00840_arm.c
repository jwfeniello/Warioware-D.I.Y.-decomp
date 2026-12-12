/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestChannelClose_0201dd94 main_0201dd94_usa_m2c_consensus_sweep_sp2p4_natural
#define RequestChannelTransition main_0201def8_usa_m2c_consensus_sweep_sp2p4_natural
#define CopyChannelPeerRecord main_0201dffc_usa_m2c_consensus_sweep_sp2p4_byte
#define GetLastChannelState target_0201e430
#define MemCopyWrapper target_0201856c
#define QueueChannelTransition target_0201e300
#define ClearChannelCounters target_0201ea74
#define MemCopyAsm target_020956d8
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
s32 QueueChannelTransition(void *, s32);
s32 GetLastChannelState(void *);
void MemCopyWrapper(s32);
void ClearChannelCounters(void *);
void MemCopyAsm(void *, u32, u32);

void RequestChannelClose_0201dd94(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x23CC) != 0) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x23C5) = 1;
    if (GetLastChannelState(arg0) != 0xA) {
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 0x23C3) == 0) {
        MemCopyWrapper(0x162D);
    }
    QueueChannelTransition(arg0, 3);
}

void RequestChannelTransition(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x23CC) != 0) {
        return;
    }
    if ((GetLastChannelState(arg0) != 6) && (GetLastChannelState(arg0) != 4)) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x23C6) = 1;
    if (M2C_FIELD(arg0, u8 *, 0x23C4) == 0) {
        MemCopyWrapper(0x16A0);
    }
    QueueChannelTransition(arg0, 3);
    ClearChannelCounters(arg0);
}

s32 CopyChannelPeerRecord(void *arg0, u32 arg1) {
    s32 temp_r0;

    if (arg1 >= 4U) {
        MemCopyWrapper(0x16CD);
    }
    temp_r0 = (arg1 * 0xC4) + (s32) (((void *)arg0) + 0x1C94);
    if ((u32) M2C_FIELD(temp_r0, u16 *, 0xC0) <= 0x3CU) {
        return 0;
    }
    MemCopyAsm((void *) temp_r0, (u32) (((void *)arg0) + 0x22B4), 0xC4U);
    return 1;
}

