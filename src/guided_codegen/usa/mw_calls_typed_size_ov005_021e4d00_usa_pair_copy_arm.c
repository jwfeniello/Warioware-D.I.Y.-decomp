/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectChannelPeerForTransfer ov005_021e4d00_usa_pair_copy
#define IsChannelCounterAbove60 target_0201df68
#define CopyChannelPeerRecord target_0201dffc
#define SelectMatchingChannelPeer target_0201e050
#define GetTransferModeIndex target_021ff568
#define RequestChannelClose_0201de8c target_0201de8c
#define QueueTransferProfileName target_021ff878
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

struct Data_RequestChannelClose_0201de8c_arg0 {
    u8 padding_0[9156];
    u8 field_23c4;
};
struct Data_SelectMatchingChannelPeer_arg0 {
    u8 padding_0[9076];
    u16 field_2374;
};
struct Data_func_ov005_021ff568_arg0 {
    u8 padding_0[9700];
    u32 field_25e4;
};
#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_02204fa0;
extern struct Data_RequestChannelClose_0201de8c_arg0 *target_021a2b34;
s32 IsChannelCounterAbove60(void *, u32);
s32 CopyChannelPeerRecord(void *, u32);
s32 SelectMatchingChannelPeer(struct Data_SelectMatchingChannelPeer_arg0 *);
s32 GetTransferModeIndex(struct Data_func_ov005_021ff568_arg0 *);
u8 RequestChannelClose_0201de8c(struct Data_RequestChannelClose_0201de8c_arg0 *, s32);
void QueueTransferProfileName(void *);

void SelectChannelPeerForTransfer(void *arg0) {
    struct Data_RequestChannelClose_0201de8c_arg0 *temp_r5;
    u32 var_r4;

    temp_r5 = target_021a2b34;
    if (temp_r5->field_23c4 == 0) {
        RequestChannelClose_0201de8c(temp_r5, GetTransferModeIndex((struct Data_func_ov005_021ff568_arg0 *) arg0));
        return;
    }
    var_r4 = 0;
    while (var_r4 < 3U) {
        if ((IsChannelCounterAbove60(temp_r5, var_r4) != 0) && (CopyChannelPeerRecord(temp_r5, var_r4) != 0) && (SelectMatchingChannelPeer((struct Data_SelectMatchingChannelPeer_arg0 *) temp_r5) != 0)) {
            QueueTransferProfileName(arg0);
            {
                typedef struct { u32 x; u32 y; } Pair;
                *(Pair *)&(M2C_FIELD(arg0, s32 *, 0x2588)) = *(const Pair *)&(M2C_FIELD(&target_02204fa0, s32 *, 0x788));
            }
            return;
        }
        var_r4 += 1;
    }
    return;
}
