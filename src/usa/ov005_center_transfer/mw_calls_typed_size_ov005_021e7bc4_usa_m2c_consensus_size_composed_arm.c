/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransferRetryQueueState ov005_021e7bc4_usa_m2c_consensus_size_composed
#define CheckTransferSecondaryDoneAndFlag target_021fffd8
#define CheckTransferRetryLimit target_0220139c
#define GetTransferBuffer_02202904 target_02202904
#define QueueTransferChannelItem target_021ff694
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02204fa0;
s32 CheckTransferSecondaryDoneAndFlag();
s32 CheckTransferRetryLimit();
void * GetTransferBuffer_02202904();
void QueueTransferChannelItem();

void TransferRetryQueueState(void *arg0) {
    struct {
        s32 sp0;
    } frame;

    if ((CheckTransferSecondaryDoneAndFlag() == 0) && (M2C_FIELD(M2C_FIELD(arg0, void **, 0x28E7C), s32 *, 0x5C) == 3)) {
        if (CheckTransferRetryLimit(arg0) != 0) {
            frame.sp0 = 0;
            QueueTransferChannelItem(arg0, 0, GetTransferBuffer_02202904(arg0, M2C_FIELD(arg0, void ***, 0x25B8), &frame.sp0), frame.sp0);
            M2C_FIELD(arg0, s32 *, 0x2614) = frame.sp0;
            M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xee8);
        }
    }
}

