/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceIfTransferContextReady ov005_021eaaa0_usa_m2c_sweep_sp2p4_aggregate
#define StartTransferRequestIfAvailable ov005_021eac0c_usa_m2c_sweep_sp2p4_aggregate
#define RequestTransferCommandOrFlag ov005_021eac70_usa_m2c_sweep_sp2p4_aggregate
#define RequestTransferRecordsAndSetCallback ov005_021eb1cc_usa_m2c_sweep_sp2p4_aggregate
#define GetTransferContext_020263b8 target_020263b8
#define RequestWithFlag target_02026764
#define Transfer_Call02022294 target_020266e4
#define Transfer_GetWord31E8 target_02026780
#define Transfer_Call02022360 target_020267d0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK RequestWithFlag();
extern M2C_UNK target_02203ae0;
extern M2C_UNK target_02203b10;
extern M2C_UNK target_02203b18;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_022082b0;
extern void *target_021a2b90;
s32 GetTransferContext_020263b8();
s32 Transfer_Call02022294();
s32 Transfer_GetWord31E8();
s32 Transfer_Call02022360();

void AdvanceIfTransferContextReady(void *arg0) {
    s32 var_r0;

    if (Transfer_Call02022360(GetTransferContext_020263b8(), 0) == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xbd8);
}

void StartTransferRequestIfAvailable(void *arg0) {
    s32 var_r0;

    if (Transfer_Call02022294(GetTransferContext_020263b8(), 1) == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        return;
    }
    RequestWithFlag(GetTransferContext_020263b8(), &target_02203b18, &target_022082b0, &target_022082b0);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xbc8);
}

void RequestTransferCommandOrFlag(void *arg0) {
    s32 temp_r5;

    temp_r5 = GetTransferContext_020263b8();
    if (Transfer_GetWord31E8() != 0) {
        M2C_FIELD(target_021a2b90, s8 *, 0x1041) = 1;
        M2C_FIELD(target_021a2b90, s8 *, 0x1042) = 1;
    } else {
        RequestWithFlag(temp_r5, &target_02203b10, &target_022082b0, &target_022082b0);
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x4b0);
}

void RequestTransferRecordsAndSetCallback(void *arg0) {
    RequestWithFlag(GetTransferContext_020263b8(), &target_02203ae0, &target_022082b0, &target_022082b0);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x58);
}

