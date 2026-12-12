/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSoundStreamIfInactive main_020183a4_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define StopSoundStreamIfActive main_020183dc_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define FlushAndStartDmaTransfer target_02017888
#define StopActiveChannelIfFlagged target_020178dc
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

u32 FlushAndStartDmaTransfer(void *);
u32 StopActiveChannelIfFlagged(void *);

void StartSoundStreamIfInactive(void *arg0) {
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x1034) << 0x1F) >> 0x1F) != 0) {
        return;
    }
    FlushAndStartDmaTransfer(arg0);
    M2C_FIELD(arg0, u8 *, 0x1034) = (u8) ((M2C_FIELD(arg0, u8 *, 0x1034) & ~1) | 1);
}

void StopSoundStreamIfActive(void *arg0) {
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x1034) << 0x1F) >> 0x1F) == 0) {
        return;
    }
    StopActiveChannelIfFlagged(arg0);
    M2C_FIELD(arg0, u8 *, 0x1034) = (u8) (M2C_FIELD(arg0, u8 *, 0x1034) & ~1);
}

