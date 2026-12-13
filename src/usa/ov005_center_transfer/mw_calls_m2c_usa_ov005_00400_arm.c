/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferButton12Enabled ov005_021f1550_usa_m2c
#define SetTransferSlotEnabled target_0220185c
#define IsTransferRecordSetEmpty target_021efa54
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 SetTransferSlotEnabled();
extern void *target_021a2b90;
s32 IsTransferRecordSetEmpty();

void UpdateTransferButton12Enabled(void *arg0, M2C_UNK arg1) {
    s32 var_r2;

    if (IsTransferRecordSetEmpty() == 0) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    if (M2C_FIELD(arg0, s32 *, 0x25F0) == 1) {
        if ((s32) M2C_FIELD(target_021a2b90, s32 *, 0x1BC4) > 0) {
            var_r2 = 1;
        } else {
            var_r2 = 0;
        }
    }
    SetTransferSlotEnabled(arg0, 0x12, var_r2, arg1);
}

