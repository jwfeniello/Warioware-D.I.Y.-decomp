/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendTransferModeAndPrompt ov005_021e6d28_usa_condition
#define ShowTransferSelectionPreview target_021fae40
#define QueueTransferChannelRequest target_021ff5e0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK ShowTransferSelectionPreview();
M2C_UNK QueueTransferChannelRequest();
extern M2C_UNK target_02204fa0;

void SendTransferModeAndPrompt(void *arg0) {
    M2C_UNK var_r1;

    M2C_FIELD(arg0, s32 *, 0x25B8) = (s32) M2C_FIELD(arg0, s32 *, 0x25CC);
    QueueTransferChannelRequest(arg0, 0, arg0 + 0x25B8, 4);
    {
        switch (M2C_FIELD(arg0, u8 *, 0x25A1)) {
        default:
            var_r1 = 0;
            break;
        case 0:
            var_r1 = 1;
            break;
        }
    }
    ShowTransferSelectionPreview(arg0, var_r1, 0, 0);
    M2C_FIELD(arg0, s8 *, 0x261C) = 0;
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xfc8);
}
