/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTrackSettingsPrompt ov018_021e6054_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
#define IsSoundSlotEnabled target_021ec084
#define SetControlVisibility target_0200ea20
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define MemCopyAsm target_020956d8
#define SelectInstrumentEditingTab target_021e5240
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define DrawPromptWindowFrame target_021ea640
#define SetPromptMessageAndShow target_021f8570
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK target_020bfc00;
extern s32 gMusicEditPatternIndex;
extern s32 gMusicEditSong;
extern void *target_021a2c4c;
s32 IsSoundSlotEnabled(void);
void SetControlVisibility(void *, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void AnimatePromptTextFromTable(void *, void *, s32, s32);
void MemCopyAsm(void *, u32, u32);
void SelectInstrumentEditingTab(void *, void *);
void SetSoundEditorPanelFlags_021e6f48(void *, s32);
void DrawPromptWindowFrame(void *);
void SetPromptMessageAndShow(void *, void *, s16, s32);

void OpenTrackSettingsPrompt(void *arg0, void *arg1) {
    if (IsSoundSlotEnabled() != 0) {
        return;
    }
    M2C_FIELD(arg0, Copy2 *, 0x94) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, 0);
    SetSoundEditorPanelFlags_021e6f48(arg0, 1);
    SetControlVisibility(arg0 + 0x4924, 0);
    MemCopyAsm((void *) ((gMusicEditPatternIndex * 0x114) + (gMusicEditSong + 7)), (u32) (arg0 + 0x2BBD1), 0x114U);
    if ((u32) (M2C_FIELD(arg0, s32 *, 0x2B740) - 1) <= 1U) {
        SelectInstrumentEditingTab(arg0, arg0 + 0x44D4);
    }
    AnimatePromptTextFromTable(arg0, arg1, 0, -1);
    DrawPromptWindowFrame(arg0);
    SetPromptMessageAndShow(arg0 + 0x2CFB4, arg0 + 0x24E8, 0x300, 0x120002);
    M2C_FIELD(arg0, s8 *, 0x2BE68) = 1;
    if (target_021a2c4c != NULL) {
        M2C_FIELD(target_021a2c4c, s16 *, 0x10) = 1;
    }
}

