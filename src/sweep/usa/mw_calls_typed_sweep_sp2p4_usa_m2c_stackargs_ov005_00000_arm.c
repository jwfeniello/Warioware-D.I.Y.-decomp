/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReplaceOwnedObject_021dfba8 ov005_021dfba8_usa_m2c_stackargs_sweep_sp2p4_natural
#define DestroyTransferChannelMembers target_021dfb78
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
#define NULL 0

void * DestroyTransferChannelMembers(void *);
void OperatorDelete_02002878(void *);

void ReplaceOwnedObject_021dfba8(void **arg0, void *arg1) {
    void *temp_r4;

    temp_r4 = *arg0;
    if (temp_r4 == arg1) {
        return;
    }
    if (temp_r4 != NULL) {
        DestroyTransferChannelMembers(temp_r4);
        OperatorDelete_02002878(temp_r4);
    }
    *arg0 = arg1;
}

