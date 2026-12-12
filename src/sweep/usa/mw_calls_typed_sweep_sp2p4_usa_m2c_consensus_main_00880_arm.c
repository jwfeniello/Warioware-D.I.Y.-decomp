/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueryChannelIfActive main_0201ebb8_usa_m2c_consensus_sweep_sp2p4_natural
#define WM_GetLinkLevel target_0209eadc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 WM_GetLinkLevel(void);

s32 QueryChannelIfActive(void *arg0) {
    if ((M2C_FIELD(arg0, u8 *, 0x23BF) == 0) && (M2C_FIELD(arg0, s32 *, 0x2378) == 0)) {
        return 0;
    }
    return WM_GetLinkLevel();
}

