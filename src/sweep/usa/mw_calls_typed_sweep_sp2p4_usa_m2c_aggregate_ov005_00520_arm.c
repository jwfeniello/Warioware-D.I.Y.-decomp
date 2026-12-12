/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferWidgetState ov005_021f678c_usa_m2c_sweep_sp2p4_aggregate
#define GetTransferContext_020263b8 target_020263b8
#define gNoCallback target_020bfc00
#define Transfer_Call02022294 target_020266e4
#define FindLatestTransferRecordByDate target_021f60fc
#define IsTransferWidgetActive target_02202b54
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK target_021f2db0();
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02205fa0;
extern void *target_021a2b90;
s32 GetTransferContext_020263b8();
s32 Transfer_Call02022294();
s32 FindLatestTransferRecordByDate();
s32 IsTransferWidgetActive();

void UpdateTransferWidgetState(void *arg0) {
    s32 var_r0;

    target_021f2db0(arg0, 1);
    if (M2C_FIELD(target_021a2b90, u8 *, 0x1D90) != 0) {
        return;
    }
    if (IsTransferWidgetActive(arg0) == 0) {
        return;
    }
    if (Transfer_Call02022294(GetTransferContext_020263b8(), 1) == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        return;
    }
    GetTransferContext_020263b8();
    if (FindLatestTransferRecordByDate(arg0) != 0) {
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x418);
        return;
    }
    M2C_FIELD(target_021a2b90, s8 *, 0) = 1;
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

