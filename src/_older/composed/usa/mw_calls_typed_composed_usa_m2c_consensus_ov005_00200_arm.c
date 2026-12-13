/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTransferBufferSend ov005_021e8d68_usa_m2c_consensus_composed
#define GetTransferBuffer_02202904 target_02202904
#define QueueTransferChannelItem target_021ff694
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02205fa0;
void * GetTransferBuffer_02202904();
void QueueTransferChannelItem();

void QueueTransferBufferSend(void *arg0) {
    struct {
        s32 sp0;
    } frame;

    frame.sp0 = 0;
    QueueTransferChannelItem(arg0, 0, GetTransferBuffer_02202904(arg0, M2C_FIELD(arg0, void ***, 0x25B8), &frame.sp0), frame.sp0);
    M2C_FIELD(arg0, s32 *, 0x2614) = frame.sp0;
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x3f8);
}

