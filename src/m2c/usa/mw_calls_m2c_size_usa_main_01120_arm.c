/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckNetworkRequestReady main_02025d0c_usa_m2c
#define TransferAssertFailed target_02020b8c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 TransferAssertFailed();

s32 CheckNetworkRequestReady(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0xFF0) != 0) {
        TransferAssertFailed(0x1D33);
    }
    if (M2C_FIELD(arg0, u8 *, 0xFEC) == 0) {
        M2C_FIELD(arg0, s32 *, 0xFF0) = 0;
        M2C_FIELD(arg0, u8 *, 0xFF4) = 1U;
        return 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0xFF0) != 0) {
        M2C_FIELD(arg0, s32 *, 0xFF0) = 0;
        M2C_FIELD(arg0, u8 *, 0xFF4) = 1U;
        return 0;
    }
    if (M2C_FIELD(arg0, u8 *, 0xFF4) != 0) {
        M2C_FIELD(arg0, s32 *, 0xFF0) = 0;
        M2C_FIELD(arg0, u8 *, 0xFF4) = 1U;
        return 0;
    }
    return 1;
}

