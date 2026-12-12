/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleEditorPromptButtonWithSelection ov019_021e33f8_usa_scene_pairs
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc_a4
#define ConfigurePromptPositions_02038a28 target_02038a28
#define SetEditorPanelInputDisabled target_021e31d0_a4
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_0220b5e0;
extern s32 gMessageBank;
extern s8 target_021a2b62;
s32 target_02206b60();
s8 *  GetMessageString(M2C_UNK *, s32, s32, s32);
void  SetEditorPanelInputDisabled(void *, s32, s32, s32);
void ActivateButtonAndPlaySound();
void ConfigurePromptPositions_02038a28();
void target_021e31d0();

void HandleEditorPromptButtonWithSelection(void *arg0, void *arg1) {
    Copy2 local_30_2;
    Copy2 local_28_2;
    Copy2 local_20_2;
    Copy2 local_18_2;
    s32 outgoing_14;
    s32 outgoing_10;
    s32 outgoing_c;
    s32 outgoing_8;
    s32 outgoing_4;
    s32 outgoing_0;

    s32 temp_r2;
    s32 temp_r2_2;
    s32 temp_r2_4;
    s32 temp_r5;
    s8 *temp_r2_3;
    s8 *temp_r2_5;

    temp_r5 = target_02206b60(arg0);
    temp_r2 = temp_r5;
    outgoing_0 = 0;
    ActivateButtonAndPlaySound(arg0, arg1, temp_r2, 1, outgoing_0);
    if (temp_r5 == 0) {
        target_021a2b62 = 2;
        SetEditorPanelInputDisabled(arg0, 1, (s32) &target_021a2b62, 2);
        (*(s32 *)&local_28_2.word[0]) = M2C_FIELD(&target_0220b5e0, s32 *, 0x450);
        (*(s32 *)&local_28_2.word[1]) = M2C_FIELD(&target_0220b5e0, s32 *, 0x454) - 0x70;
        (*(s32 *)&local_30_2.word[0]) = M2C_FIELD(&target_0220b5e0, s32 *, 0x4E0);
        temp_r2_2 = M2C_FIELD(&target_0220b5e0, s32 *, 0x4E4) - 0x70;
        (*(s32 *)&local_30_2.word[1]) = temp_r2_2;
        temp_r2_3 = GetMessageString(&gMessageBank, 0x140056, temp_r2_2, M2C_FIELD(&target_0220b5e0, s32 *, 0x4E0));
        outgoing_0 = (*(s32 *)&local_30_2.word[0]);
        outgoing_4 = (*(s32 *)&local_30_2.word[1]);
        outgoing_8 = (*(s32 *)&local_28_2.word[0]);
        outgoing_c = (*(s32 *)&local_28_2.word[1]);
        outgoing_10 = M2C_FIELD(&target_020bfc00, s32 *, 0);
        outgoing_14 = M2C_FIELD(&target_020bfc00, s32 *, 4);
        ConfigurePromptPositions_02038a28(arg0, arg0 + 0x299C, (s32) temp_r2_3, 0x280, local_30_2, local_28_2, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
        return;
    }
    target_021e31d0(arg0, 1);
    (*(s32 *)&local_18_2.word[0]) = M2C_FIELD(&target_0220b5e0, s32 *, 0x190);
    (*(s32 *)&local_18_2.word[1]) = M2C_FIELD(&target_0220b5e0, s32 *, 0x194) - 0x70;
    (*(s32 *)&local_20_2.word[0]) = M2C_FIELD(&target_0220b5e0, s32 *, 0x448);
    temp_r2_4 = M2C_FIELD(&target_0220b5e0, s32 *, 0x44C) - 0x70;
    (*(s32 *)&local_20_2.word[1]) = temp_r2_4;
    temp_r2_5 = GetMessageString(&gMessageBank, 0x140057, temp_r2_4, M2C_FIELD(&target_0220b5e0, s32 *, 0x448));
    outgoing_0 = (*(s32 *)&local_20_2.word[0]);
    outgoing_4 = (*(s32 *)&local_20_2.word[1]);
    outgoing_8 = (*(s32 *)&local_18_2.word[0]);
    outgoing_c = (*(s32 *)&local_18_2.word[1]);
    outgoing_10 = M2C_FIELD(&target_020bfc00, s32 *, 0);
    outgoing_14 = M2C_FIELD(&target_020bfc00, s32 *, 4);
    ConfigurePromptPositions_02038a28(arg0, arg0 + 0x299C, (s32) temp_r2_5, 0x280, local_20_2, local_18_2, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}
