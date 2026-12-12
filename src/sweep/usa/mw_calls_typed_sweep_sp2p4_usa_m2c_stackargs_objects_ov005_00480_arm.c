/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferAlternatePromptB ov005_021f606c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SelectTransferDialogSprites target_021fc8ec
#define ConfigurePromptWindow_020386ec target_020386ec
#define StartAlternateTransferPromptAction target_021fc350
#define ShowTransferMenuPrompt target_021fcb2c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205e08;
extern s32 gMessageBank;
s8 * GetMessageString();
void * SelectTransferDialogSprites();
void ConfigurePromptWindow_020386ec();
void StartAlternateTransferPromptAction();
void ShowTransferMenuPrompt();

void ShowTransferAlternatePromptB(void *arg0) {
    Copy2 local_0_2;

    void *temp_r4;

    StartAlternateTransferPromptAction(arg0, M2C_FIELD(&target_02205e08, const Copy2 *, 0x0));
    temp_r4 = SelectTransferDialogSprites(arg0, 0xBU);
    ShowTransferMenuPrompt(arg0, GetMessageString(&gMessageBank, 0x7003E), temp_r4, arg0 + 0x28B4C);
    (*(s32 *)&local_0_2.word[0]) = M2C_FIELD(&target_02204fa0, s32 *, 0xEE0);
    (*(s32 *)&local_0_2.word[1]) = M2C_FIELD(&target_02204fa0, s32 *, 0xEE4) - 0x70;
    ConfigurePromptWindow_020386ec(arg0, temp_r4, local_0_2);
}

