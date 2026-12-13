/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeTransferRecordChecksums ov005_021f2424_usa_m2c_composed
#define GetTransferBuffer_0220298c target_0220298c
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
#define ResetTransferStreamState target_0220348c
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_Call02022360 target_020267d0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

typedef struct { u32 word[2]; } Copy2;
M2C_UNK ComputeRecordChecksum();
M2C_UNK ComputeSaveRecordChecksum();
M2C_UNK ResetTransferStreamState();
extern M2C_UNK target_02204fa0;
s32 GetTransferContext_020263b8();
s32 Transfer_Call02022360();
s32 GetTransferBuffer_0220298c();

void ComputeTransferRecordChecksums(void *arg0) {
    struct {
        s32 sp0;
    } frame;

    s32 temp_r4;
    s32 var_r0;

    if (Transfer_Call02022360(GetTransferContext_020263b8(), 1) == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        return;
    }
    temp_r4 = GetTransferBuffer_0220298c(arg0, 0, NULL);
    ComputeRecordChecksum();
    ComputeSaveRecordChecksum(temp_r4);
    frame.sp0 = 0;
    ResetTransferStreamState(arg0, GetTransferBuffer_0220298c(arg0, 0, &frame.sp0), frame.sp0);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x6e0);
}

