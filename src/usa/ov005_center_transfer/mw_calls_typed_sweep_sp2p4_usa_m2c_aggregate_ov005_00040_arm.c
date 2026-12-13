/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleTransferChannelRefresh ov005_021e4e54_usa_m2c_sweep_sp2p4_aggregate
#define UpdateTransferChannelInfo target_021ff8f0
#define ResetChannelIfMode4 target_021ff968
#define IsTransferChannelIdle target_021ff5a0
#define HandleTransferChannelChoiceState target_021ffa80
#define IsTransferWidgetActive target_02202b54
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK UpdateTransferChannelInfo();
M2C_UNK ResetChannelIfMode4();
extern M2C_UNK target_02205fa0;
s32 IsTransferChannelIdle();
s32 HandleTransferChannelChoiceState();
s32 IsTransferWidgetActive();

s32 HandleTransferChannelRefresh(void *arg0) {
    if (IsTransferWidgetActive() == 0) {
        return 1;
    }
    if (IsTransferChannelIdle(arg0) != 0) {
        ResetChannelIfMode4(arg0);
        UpdateTransferChannelInfo(arg0);
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x170);
        return 1;
    }
    if (HandleTransferChannelChoiceState(arg0, 1, 1, 0) == 0) {
        return 1;
    }
    return 0;
}

