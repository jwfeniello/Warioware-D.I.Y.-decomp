/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowAlternateTransferPrompt ov005_021eef98_usa_coord_pairs
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SelectTransferDialogSprites target_021fc8ec
#define ShowTransferSelectionPreview target_021fae40
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec_a296093163
#define StartAlternateTransferPromptAction target_021fc350_a3935904891
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02205fa0;
extern M2C_UNK target_02206330;
extern s32 gMessageBank;
s8 * GetMessageString(M2C_UNK *, s32);
void * SelectTransferDialogSprites(void *, u32);
void ShowTransferSelectionPreview(void *, s32, s8, s8);
void ShowTransferMenuPrompt(void *, s8 *, void *, void *);

void ShowAlternateTransferPrompt(void *arg0) {
    extern void ConfigurePromptWindow_020386ec(void *, void *, Copy2);
    extern void StartAlternateTransferPromptAction(void *, Copy2);
    Copy2 local_0_2;

    void *temp_r5;

    StartAlternateTransferPromptAction(arg0, M2C_FIELD(&target_02206330, const Copy2 *, 0x0));
    temp_r5 = SelectTransferDialogSprites(arg0, 5U);
    ShowTransferMenuPrompt(arg0, GetMessageString(&gMessageBank, 0x7003F), temp_r5, arg0 + 0x28B4C);
    local_0_2 = M2C_FIELD(&target_02205fa0, const Copy2 *, 0x380);
    local_0_2.word[1] = local_0_2.word[1] - 0x70;
    ConfigurePromptWindow_020386ec(arg0, temp_r5, local_0_2);
    ShowTransferSelectionPreview(arg0, 3, 0, 0);
}
