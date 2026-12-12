/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsRecordSlotUsed ov014_021e2330_usa_m2c_consensus_abi_sweep_sp2p4_byte
#define IsPaintLayerNonEmpty target_02032224
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

s32 IsPaintLayerNonEmpty(void *, M2C_UNK *);

s32 IsRecordSlotUsed(void *arg0, s32 *arg1, s32 arg2) {
    if (arg1 == NULL) {
        return 0;
    }
    if (IsPaintLayerNonEmpty(arg1, (s32 *) arg2) != 0) {
        return 1;
    }
    if (M2C_FIELD((((void *)arg1) + arg2), u8 *, 0x3100) != 0) {
        return 1;
    }
    return 0;
}

