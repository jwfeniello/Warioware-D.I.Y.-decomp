/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTransferChannelIdle ov005_021ff5a0_usa_m2c
#define GetTransferModeIndex ov005_021ff568_usa_m2c
#define gMpMgr target_021a2b34
#define GetTransferChannelMode target_0201dc78
#define CountActiveChannels target_0201e204
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern void *gMpMgr;
s32 GetTransferChannelMode();
u32 CountActiveChannels();

s32 IsTransferChannelIdle(void) {
    void *temp_r4;

    temp_r4 = gMpMgr;
    if ((GetTransferChannelMode(temp_r4) == 4) || (CountActiveChannels(temp_r4) < 2U)) {
        return 1;
    }
    return 0;
}

s32 GetTransferModeIndex(void *arg0) {
    s32 temp_r1;
    s32 var_r0;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0x25E4);
    var_r0 = 0;
    switch (temp_r1) {
    case 2:
        var_r0 = 3;
        
    default:
        return var_r0;
    case 0:
        return 1;
    case 1:
        return 2;
    }
}

