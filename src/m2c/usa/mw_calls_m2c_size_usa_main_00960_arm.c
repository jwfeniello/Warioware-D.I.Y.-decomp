/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginTransferOperation main_02020c98_usa_m2c
#define FinishPendingOperation main_02020ce8_usa_m2c
#define TransferAssertFailed target_02020b8c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 TransferAssertFailed();

void BeginTransferOperation(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        TransferAssertFailed(0x1A8);
    }
    if (M2C_FIELD(arg0, u8 *, 3) != 0) {
        TransferAssertFailed(0x1A9);
    }
    if (M2C_FIELD(arg0, u8 *, 2) == 0) {
        M2C_FIELD(arg0, u8 *, 4) = 0U;
        M2C_FIELD(arg0, s8 *, 1) = 1;
    }
}

void FinishPendingOperation(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 2) == 0) {
        TransferAssertFailed(0x1B6);
    }
    if (M2C_FIELD(arg0, u8 *, 1) != 0) {
        TransferAssertFailed(0x1B7);
    }
    if (M2C_FIELD(arg0, u8 *, 4) == 0) {
        M2C_FIELD(arg0, u8 *, 2) = 0U;
        M2C_FIELD(arg0, s8 *, 3) = 1;
    }
}

