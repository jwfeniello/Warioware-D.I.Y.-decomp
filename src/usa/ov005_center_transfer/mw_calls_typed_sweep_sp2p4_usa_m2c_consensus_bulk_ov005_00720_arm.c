/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferStateDialog ov005_02201084_usa_m2c_consensus_bulk_sweep_sp2p4_value_0
#define GetTransferContext_020263b8 target_020263b8
#define IsTransferStateBReady target_020264d8
#define ShowMenuStatusDetails target_02200164
#define OpenMenuActionDialog target_02200344
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

typedef struct { u32 word[2]; } Copy2;
M2C_UNK * GetTransferContext_020263b8();
s32 IsTransferStateBReady();
void ShowMenuStatusDetails();
void OpenMenuActionDialog();

void OpenTransferStateDialog(void *arg0) {
    extern const Copy2 target_02205198_a902;
    extern const Copy2 target_022058e0_a902;
    if (IsTransferStateBReady((void **) GetTransferContext_020263b8()) != 0) {
        ShowMenuStatusDetails(arg0, target_02205198_a902);
        return;
    }
    OpenMenuActionDialog(arg0, target_022058e0_a902);
}

