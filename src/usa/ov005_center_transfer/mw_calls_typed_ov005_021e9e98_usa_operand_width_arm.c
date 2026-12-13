/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransferReplyWidgetSelection ov005_021e9e98_usa_operand_width
#define gNoCallback target_020bfc00
#define IsTransferWidgetActive target_02202b54
#define ReadTransferSelectionAndReply target_021e5a34
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
s32 IsTransferWidgetActive();
u32 ReadTransferSelectionAndReply();

void TransferReplyWidgetSelection(void *arg0) {
    u32 temp_r0;

    if (IsTransferWidgetActive() == 0) {
        return;
    }
    temp_r0 = ReadTransferSelectionAndReply(M2C_FIELD(arg0, s32 *, 0x28E7C), 1);
    M2C_FIELD(arg0, u32 *, 0x28E90) = temp_r0;
    switch (temp_r0) {
    case 0:
        break;
    case 7:
    case 8:
    case 9:
        M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
        return;
    default:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        M2C_FIELD(arg0, s8 *, 0x28E8C) = 1;
        return;
    }
}
