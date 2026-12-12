/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueTransferRecordBuffers ov005_022024a8_usa_context
#define LoadTransferRecordArchive target_0202b44c
#define QueueTransferChannelRequest target_021ff5e0
#define QueueTransferChannelItem target_021ff694
#define NormalizeTransferMode target_0220247c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


 LoadTransferRecordArchive();
 QueueTransferChannelRequest();
 QueueTransferChannelItem();
extern M2C_UNK target_021c5d28;
extern s32 target_021a2d24;
extern s32 NormalizeTransferMode();

void QueueTransferRecordBuffers(void *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    if (arg2 != 0) {
        if (arg4 != 0) {
            LoadTransferRecordArchive((s32) &target_021a2d24, NormalizeTransferMode(arg1));
        }
        QueueTransferChannelRequest(arg0, 0, &target_021c5d28, 0x5B00);
    }
    if (arg3 == 0) {
        return;
    }
    QueueTransferChannelItem(arg0, 0, (arg1 * 0x5B00) + M2C_FIELD(arg0, s32 *, 0x39FA4), 0x5B00);
}

