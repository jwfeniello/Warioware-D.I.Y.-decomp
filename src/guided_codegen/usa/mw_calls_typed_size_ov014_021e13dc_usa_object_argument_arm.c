/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenRecordPanelPrompt ov014_021e13dc_usa_object_argument
#define GetScenePromptConfig target_0203a2dc
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define SizePromptToText target_020388fc
#define gMessageBank target_021a2760
#define gEditLock target_021a2c24
#define GetMessageString target_0200c3cc
#define PickRandomSceneVariant_021e268c target_021e268c
#define gNoCallback target_020bfc00_a902
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
M2C_UNK PlaySoundEffect();
M2C_UNK SetSpriteAnimationIndex();
M2C_UNK ConfigurePromptWindow_020386ec();
M2C_UNK SizePromptToText();
M2C_UNK GetScenePromptConfig();
extern M2C_UNK target_0219f010;
extern M2C_UNK gMessageBank;
extern s32 gEditLock;
s32 GetMessageString();
s32 PickRandomSceneVariant_021e268c();

void OpenRecordPanelPrompt(s32 arg0) {
    extern const Copy2 gNoCallback;
    SizePromptToText(arg0, arg0 + 0x2604, GetMessageString(&gMessageBank, PickRandomSceneVariant_021e268c(arg0)), 0x280, 1, 0xB, 0xC, 0x14);
    ConfigurePromptWindow_020386ec(arg0, arg0 + 0x6834, gNoCallback);
    SetSpriteAnimationIndex(arg0 + 0x68FC, 0x53);
    switch (gEditLock) {
    case 0:
    case 4:
        GetScenePromptConfig(arg0 + 0x6834, 0x10);
        break;
    case 2:
        GetScenePromptConfig(arg0 + 0x6834, 0x12);
        break;
    }
    PlaySoundEffect(arg0 + 0x120, 0x58);
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 1;
}
