/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseTransferModeAndSave ov005_021e44b0_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ShowTransferIntroMessage ov005_021e506c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define gSaveManagerHigh target_021cad24
#define gMessageBank target_021a2760
#define gSaveManager target_021a2d24
#define GetMessageString target_0200c3cc
#define CommitSaveWithWorkerSync target_0202c25c
#define ShowTransferModePanel target_021e4690
#define SetTransferPromptCallback target_021fc004
#define SetTransferDialogText target_021fc71c
#define SetTransferPromptEnabled target_02201bec
#define StartTransferPromptAnimation target_02202800
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK gSaveManagerHigh;
extern s32 gMessageBank;
extern s32 gSaveManager;
s8 * GetMessageString();
void SetControlVisibility();
void CommitSaveWithWorkerSync();
void ShowTransferModePanel();
void SetTransferPromptCallback();
void SetTransferDialogText();
void SetTransferPromptEnabled();
void StartTransferPromptAnimation();

void CloseTransferModeAndSave(void *arg0) {
    SetControlVisibility(arg0 + 0x6E74, 1);
    SetControlVisibility(arg0 + 0x31EC, 0);
    M2C_FIELD(arg0, s32 *, 0x255C) = 0;
    ShowTransferModePanel(arg0, 1, 1, 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
    if (M2C_FIELD(&gSaveManagerHigh, u8 *, 0xB08) == 0) {
        return;
    }
    CommitSaveWithWorkerSync(&gSaveManager);
}

void ShowTransferIntroMessage(void *arg0) {
    SetTransferPromptEnabled(arg0, 0, 0);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
    M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) & ~0x80);
    SetTransferDialogText(arg0, GetMessageString(&gMessageBank, 0x7001D), 0);
}

