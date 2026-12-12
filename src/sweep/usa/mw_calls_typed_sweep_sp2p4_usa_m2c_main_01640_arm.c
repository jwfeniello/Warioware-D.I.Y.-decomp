/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshTilesIfLoaded main_020373f0_usa_m2c_sweep_sp2p4_byte
#define CopyTilesWithDefault target_01ff87cc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 CopyTilesWithDefault();

void RefreshTilesIfLoaded(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x23D4) == 0) {
        return;
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x23B4), M2C_UNK (**)(void *, M2C_UNK), 4)(((void *)arg0) + 0x23A0, 1);
    CopyTilesWithDefault(((void *)arg0) + 0x233C, 0x26, 0x200);
}

