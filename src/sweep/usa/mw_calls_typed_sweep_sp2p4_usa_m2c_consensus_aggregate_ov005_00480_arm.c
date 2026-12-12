/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishTransferSessionCheck ov005_021f64cc_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define ValidateTransferArchive target_022013c0
#define UpdateTransferSessionCheckState target_021effe0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern s8 *target_021a2b90;
s32 ValidateTransferArchive(void *, s32);
void UpdateTransferSessionCheckState(void *);

void FinishTransferSessionCheck(void *arg0) {
    s32 temp_r1;
    s32 var_r5;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0x4B1B8);
    var_r5 = 0;
    if ((temp_r1 == 0) || (temp_r1 != 0x10000)) {
        var_r5 = 1;
    } else if (ValidateTransferArchive(arg0, 0) == 0) {
        var_r5 = 1;
    }
    if (var_r5 != 0) {
        *target_021a2b90 = 1;
        UpdateTransferSessionCheckState(arg0);
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

