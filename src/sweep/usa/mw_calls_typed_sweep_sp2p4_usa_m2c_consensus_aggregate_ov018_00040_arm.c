/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTrackSettingsPrompt ov018_021e6054_usa_m2c_consensus_sweep_sp2p4_aggregate
#define IsSoundSlotEnabled target_021ec084
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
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
#include "wwdiy/music.h"
#define NULL 0

/* A pointer to member function as two words (function, `this` adjustment). */
typedef struct { u32 word[2]; } Copy2;
extern Copy2 target_020bfc00; /* empty callback */
extern s32 gMusicEditPatternIndex;
extern MusicSong *gMusicEditSong;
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

/* Unless IsSoundSlotEnabled returns nonzero: clears the callback at 0x94,
 * activates the button, hides the control at 0x4924, copies the edited
 * pattern to editor + 0x2bbd1 (probably so the settings can be restored),
 * selects the instrument tab when the int at 0x2b740 is 1 or 2, and shows
 * the prompt window with message 0x120002. */
void OpenTrackSettingsPrompt(u8 *editor, void *button) {
    if (IsSoundSlotEnabled() != 0) {
        return;
    }
    *(Copy2 *)(editor + 0x94) = target_020bfc00;
    ActivateButtonAndPlaySound(editor, button, 0U, 1, 0);
    SetSoundEditorPanelFlags_021e6f48(editor, 1);
    SetControlVisibility(editor + 0x4924, 0);
    MemCopyAsm(&gMusicEditSong->patterns[gMusicEditPatternIndex], (u32)(editor + 0x2BBD1), sizeof(MusicPattern));
    if ((u32)(*(s32 *)(editor + 0x2B740) - 1) <= 1U) {
        SelectInstrumentEditingTab(editor, editor + 0x44D4);
    }
    AnimatePromptTextFromTable(editor, button, 0, -1);
    DrawPromptWindowFrame(editor);
    SetPromptMessageAndShow(editor + 0x2CFB4, editor + 0x24E8, 0x300, 0x120002);
    editor[0x2BE68] = 1;
    if (target_021a2c4c != NULL) {
        *(s16 *)((u8 *)target_021a2c4c + 0x10) = 1;
    }
}
