/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PrepareTransferBufferAndPrompt ov005_021ef0e0_usa_m2c_composed
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
#define ResetTransferStreamState target_0220348c
#define GetTransferBuffer_0220298c target_0220298c
#define GetTransferPromptPayloadBuffer target_022029dc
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
extern M2C_UNK target_02205fa0;
extern s32 target_021a2b80;
s32 GetTransferBuffer_0220298c();
s32 GetTransferPromptPayloadBuffer();

void PrepareTransferBufferAndPrompt(void *arg0) {
    struct {
        s32 sp0;
    } frame;

    s32 temp_r4;

    temp_r4 = GetTransferBuffer_0220298c(arg0, target_021a2b80, NULL);
    ComputeRecordChecksum();
    ComputeSaveRecordChecksum(temp_r4);
    frame.sp0 = 0;
    ResetTransferStreamState(arg0, GetTransferPromptPayloadBuffer(arg0, target_021a2b80, &frame.sp0), frame.sp0);
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x360);
}

