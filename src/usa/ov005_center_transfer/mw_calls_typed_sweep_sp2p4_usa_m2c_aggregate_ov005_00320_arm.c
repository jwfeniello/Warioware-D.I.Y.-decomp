/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTransferRecordCommand ov005_021ee530_usa_m2c_sweep_sp2p4_aggregate
#define GetTransferContext_020263b8 target_020263b8
#define Call_QueueWorkerCommand2 target_0202682c
#define Transfer_Call02022360 target_020267d0
#define GetTransferRecordInPair target_021ed528
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK Call_QueueWorkerCommand2();
extern M2C_UNK target_02203b44;
extern M2C_UNK target_02203b5c;
extern M2C_UNK target_02203b68;
extern M2C_UNK target_02205fa0;
extern s32 target_021a2b80;
extern s32 target_021a2bd0;
extern s8 *target_021a2b90;
s32 GetTransferContext_020263b8();
s32 Transfer_Call02022360();
void * GetTransferRecordInPair();

void QueueTransferRecordCommand(void *arg0) {
    s32 temp_r4;
    s32 var_r0;
    void *temp_r0;

    if (Transfer_Call02022360(GetTransferContext_020263b8(), 1) == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x490);
    temp_r4 = GetTransferContext_020263b8();
    temp_r0 = GetTransferRecordInPair(arg0, target_021a2b80, target_021a2bd0);
    M2C_FIELD(target_021a2b90, M2C_UNK **, 0x8C0) = &target_02203b44;
    M2C_FIELD(target_021a2b90, s32 *, 0x8C4) = 6;
    M2C_FIELD(target_021a2b90, s32 *, 0x8C8) = 0;
    M2C_FIELD(target_021a2b90, M2C_UNK **, 0x8D0) = &target_02203b68;
    M2C_FIELD(target_021a2b90, s32 *, 0x8D4) = 2;
    M2C_FIELD(target_021a2b90, s32 *, 0x8D8) = 0;
    Call_QueueWorkerCommand2(temp_r4, &target_02203b5c, M2C_FIELD(temp_r0, s32 *, 4), target_021a2b90 + 0x8C0, 2);
}

