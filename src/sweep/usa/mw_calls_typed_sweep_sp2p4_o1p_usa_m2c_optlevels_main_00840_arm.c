/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferChannelChecked main_0201d91c_usa_m2c_sweep_sp2p4_natural_o1p
#define MemCopyWrapper target_0201856c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK MemCopyWrapper();

s32 GetTransferChannelChecked(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x1750) == 0) {
        MemCopyWrapper(0x14AA);
    }
    return M2C_FIELD(arg0, s32 *, 0x1750);
}

