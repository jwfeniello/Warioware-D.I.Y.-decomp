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
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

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
