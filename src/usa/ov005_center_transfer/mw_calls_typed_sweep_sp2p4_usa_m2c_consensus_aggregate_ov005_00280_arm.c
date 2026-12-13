/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearTransferRecordsAndRequest ov005_021eb210_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SetStateHandler_021eb4b4 ov005_021eb4b4_usa_m2c_consensus_sweep_sp2p4_aggregate
#define EnterTransferContextState ov005_021ebd90_usa_m2c_consensus_sweep_sp2p4_aggregate
#define AdvanceTransferWidgetSequence ov005_021ec084_usa_m2c_consensus_sweep_sp2p4_aggregate
#define GetTransferContext_020263b8 target_020263b8
#define gNoCallback target_020bfc00
#define Transfer_GetWord31E8 target_02026780
#define IsTransferWidgetActive target_02202b54
#define SetTransferRequest15D target_02026790
#define ClearTransferRecordSlots target_021f0c44
#define UpdateTransferContextByte target_021ffffc
#define LoadTransferRecordData target_02202a90
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK * GetTransferContext_020263b8(void);
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02204fa0;
extern s32 target_021a2b80;
extern void *target_021a2b90;
s32 Transfer_GetWord31E8(void);
s32 IsTransferWidgetActive(void *);
void SetTransferRequest15D(void **, void *, s32, s32);
void ClearTransferRecordSlots(void *);
void UpdateTransferContextByte(void *);
void LoadTransferRecordData(void *, s32, s32);

void ClearTransferRecordsAndRequest(void *arg0) {
    s32 *temp_r4;
    s32 temp_r0;
    s32 temp_r3;

    temp_r4 = GetTransferContext_020263b8();
    temp_r0 = Transfer_GetWord31E8();
    if ((s32) M2C_FIELD(target_021a2b90, s32 *, 0x1738) > temp_r0) {
        ClearTransferRecordSlots(arg0);
    }
    M2C_FIELD(target_021a2b90, s32 *, 0xF94) = 0;
    temp_r3 = M2C_FIELD(target_021a2b90, s32 *, 0x1738);
    if ((temp_r3 > 0) && (temp_r0 >= temp_r3)) {
        SetTransferRequest15D((void **) temp_r4, target_021a2b90 + 0x173C, temp_r0 - temp_r3, temp_r3);
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xb80);
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xb78);
}

void SetStateHandler_021eb4b4(void *arg0) {
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xb58);
}

void EnterTransferContextState(void *arg0) {
    GetTransferContext_020263b8();
    UpdateTransferContextByte(arg0);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xac8);
}

void AdvanceTransferWidgetSequence(void *arg0) {
    s32 temp_r0;

    if (IsTransferWidgetActive(arg0) == 0) {
        return;
    }
    LoadTransferRecordData(arg0, target_021a2b80, 1);
    temp_r0 = target_021a2b80 + 1;
    target_021a2b80 = temp_r0;
    if (temp_r0 < 3) {
        return;
    }
    target_021a2b80 = 0;
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

