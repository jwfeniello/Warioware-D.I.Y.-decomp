/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransferPromptRegisterChannelItem ov005_021e9d5c_usa_coord_pairs
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define CloseTransferChannelSlots target_021e9df4
#define RegisterTransferChannelItem target_021e9e20
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec_a296093163
#define StartTransferPromptAction target_021fc26c_a3935904891
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_022050f8;
extern s32 gMessageBank;
s8 * GetMessageString(M2C_UNK *, s32);
void CloseTransferChannelSlots(void *);
void RegisterTransferChannelItem(void *);
void ShowTransferMenuPrompt(void *, s8 *, void *, void *);

void TransferPromptRegisterChannelItem(void *arg0) {
    extern void ConfigurePromptWindow_020386ec(void *, void *, Copy2);
    extern void StartTransferPromptAction(void *, Copy2);
    Copy2 local_0_2;

    StartTransferPromptAction(arg0, M2C_FIELD(&target_022050f8, const Copy2 *, 0x0));
    ShowTransferMenuPrompt(arg0, GetMessageString(&gMessageBank, 0x70098), NULL, arg0 + 0x28B4C);
    local_0_2 = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xC78);
    local_0_2.word[1] = local_0_2.word[1] - 0x70;
    ConfigurePromptWindow_020386ec(arg0, NULL, local_0_2);
    CloseTransferChannelSlots(M2C_FIELD(arg0, void **, 0x28E7C));
    RegisterTransferChannelItem(M2C_FIELD(arg0, void **, 0x28E7C));
}
