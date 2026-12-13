/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendTransferRecordCommand ov005_021ef03c_usa_m2c_sweep_sp2p4_aggregate_s
#define GetTransferContext_020263b8 target_020263b8
#define TransferSetCommand5 target_02026844
#define Transfer_Call02022360 target_020267d0
#define GetTransferRecordInPair target_021ed528
#define ProcessTransferRecordPair target_021ef5dc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK TransferSetCommand5();
extern M2C_UNK target_022039b4;
extern M2C_UNK target_02203b5c;
extern M2C_UNK target_02205fa0;
extern s32 target_021a2b80;
extern s32 target_021a2bd0;
s32 GetTransferContext_020263b8();
s32 Transfer_Call02022360();
u8 * GetTransferRecordInPair();
void ProcessTransferRecordPair();

void SendTransferRecordCommand(void *arg0) {
    s32 temp_r4;
    s32 var_r0;

    temp_r4 = GetTransferContext_020263b8();
    if (Transfer_Call02022360(GetTransferContext_020263b8(), 1) == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        GetTransferRecordInPair(arg0, target_021a2b80, target_021a2bd0);
        TransferSetCommand5(temp_r4, &target_02203b5c, &target_022039b4, 3, ProcessTransferRecordPair, arg0);
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x378);
    }
}

