/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferEntryNamePrompt ov005_021ee460_usa_coord_pairs
#define PlaySoundEffect target_02005ba4
#define ExpandTextMarkers target_0200c084
#define SetMessageArg target_0200c250
#define ConfigurePromptWindow_020386ec target_020386ec
#define StartAlternateTransferPromptAction target_021fc350
#define ShowTransferMenuPrompt target_021fcb2c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define GetCurrentTransferEntryName target_021ee154
#define SelectTransferDialogSprites target_021fc8ec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK PlaySoundEffect();
M2C_UNK ExpandTextMarkers();
M2C_UNK SetMessageArg();
M2C_UNK ConfigurePromptWindow_020386ec();
M2C_UNK StartAlternateTransferPromptAction();
M2C_UNK ShowTransferMenuPrompt();
extern M2C_UNK gMessageBank;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205908;
s32 GetMessageString();
s32 GetCurrentTransferEntryName();
void * SelectTransferDialogSprites();

void ShowTransferEntryNamePrompt(void *arg0) {
    Copy2 local_0_2;

    void *temp_r5;

    StartAlternateTransferPromptAction(arg0, M2C_FIELD(&target_02205908, const Copy2 *, 0x0));
    SetMessageArg(arg0 + 0x28CC8, 0xB, GetCurrentTransferEntryName(arg0));
    temp_r5 = SelectTransferDialogSprites(arg0, 1);
    ExpandTextMarkers(arg0 + 0x28CC8, GetMessageString(&gMessageBank, 0x7003D));
    ShowTransferMenuPrompt(arg0, M2C_FIELD(arg0, s32 *, 0x28CCC), temp_r5, arg0 + 0x28B4C);
    local_0_2 = M2C_FIELD(&target_02204fa0, const Copy2 *, 0x960);
    local_0_2.word[1] = local_0_2.word[1] - 0x70;
    ConfigurePromptWindow_020386ec(arg0, temp_r5, local_0_2);
    PlaySoundEffect(arg0 + 0x4BB80, 0x26);
}
