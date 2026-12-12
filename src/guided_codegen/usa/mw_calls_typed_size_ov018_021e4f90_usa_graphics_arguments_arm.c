/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSoundEditorPromptWindow ov018_021e4f90_usa_graphics_arguments
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc_a4
#define SetControlVisibility target_0200ea20
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptPositions_02038a28 target_02038a28
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define StopPlaybackAndShowControl target_021e7670
#define DrawPromptWindowFrame target_021ea640
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02207820;
extern s32 gMessageBank;
extern s32 target_021a2c24;
s8 *  GetMessageString(M2C_UNK *, s32, s32, s32);
void SetControlVisibility();
void ActivateButtonAndPlaySound();
void ConfigurePromptPositions_02038a28();
void SetSoundEditorPanelFlags_021e6f48();
void StopPlaybackAndShowControl();
void DrawPromptWindowFrame();

void ShowSoundEditorPromptWindow(void *arg0, void *arg1) {
    Copy2 local_20_2;
    Copy2 local_18_2;
    s32 outgoing_14;
    s32 outgoing_10;
    s32 outgoing_c;
    s32 outgoing_8;
    s32 outgoing_4;
    s32 outgoing_0;

    s32 temp_r2;
    s8 *temp_r2_2;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, arg1, M2C_FIELD(arg0, u8 *, 0x2B778), 1, outgoing_0);
    M2C_FIELD(arg0, Copy2 *, 0x94) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    if (M2C_FIELD(arg0, u8 *, 0x2B778) == 0) {
        if (target_021a2c24 == 1) {
            StopPlaybackAndShowControl(arg0);
            return;
        }
        (*(s32 *)&local_18_2.word[0]) = M2C_FIELD(&target_02207820, s32 *, 0x370);
        (*(s32 *)&local_18_2.word[1]) = M2C_FIELD(&target_02207820, s32 *, 0x374) - 0x70;
        (*(s32 *)&local_20_2.word[0]) = M2C_FIELD(&target_02207820, s32 *, 0x1B0);
        temp_r2 = M2C_FIELD(&target_02207820, s32 *, 0x1B4) - 0x70;
        (*(s32 *)&local_20_2.word[1]) = temp_r2;
        temp_r2_2 = GetMessageString(&gMessageBank, 0x120008, temp_r2, M2C_FIELD(&target_02207820, s32 *, 0x1B0));
        outgoing_0 = (*(s32 *)&local_20_2.word[0]);
        outgoing_4 = (*(s32 *)&local_20_2.word[1]);
        outgoing_8 = (*(s32 *)&local_18_2.word[0]);
        outgoing_c = (*(s32 *)&local_18_2.word[1]);
        outgoing_10 = M2C_FIELD(&target_020bfc00, s32 *, 0);
        outgoing_14 = M2C_FIELD(&target_020bfc00, s32 *, 4);
        ConfigurePromptPositions_02038a28(arg0, arg0 + 0x24FC, (s32) temp_r2_2, 0x300, local_20_2, local_18_2, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
        if (M2C_FIELD(arg0, s16 *, 0x26C2) != 3) {
            DrawPromptWindowFrame(arg0);
        }
        SetSoundEditorPanelFlags_021e6f48(arg0, 1);
        SetControlVisibility(arg0 + 0x4924, 0);
    }
}
