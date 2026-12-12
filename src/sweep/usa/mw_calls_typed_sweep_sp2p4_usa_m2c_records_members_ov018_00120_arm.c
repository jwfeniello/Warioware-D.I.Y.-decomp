/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RevertPendingScoreEdit ov018_021e9fbc_usa_m2c_records_members_sweep_sp2p4_byte
#define gMessageBank target_021a2760
#define gMusicEditTrack target_021a2c48
#define GetMessageString target_0200c3cc
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define SetSpriteAnimationIndex target_0200aa2c
#define SetPromptTextImmediate target_02039814
#define MemCopyAsm target_020956d8
#define PlaySoundEditorOpenCloseSound target_021e9834
#define ShowEditorPromptMessage target_021ea080
#define ClearScoreSelection target_021ea0ec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"

extern s32 gMessageBank;
extern s32 gMusicEditTrack;
s8 *GetMessageString(s32 *, s32);
void PlaySoundEffect(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void SetSpriteAnimationIndex(void *, s16);
void SetPromptTextImmediate(void *, s32);
void MemCopyAsm(void *, u32, u32);
void PlaySoundEditorOpenCloseSound(void *);
void ShowEditorPromptMessage(void *);
void ClearScoreSelection(void *);

/* Without a pending edit, just shows the editor prompt. Otherwise stops
 * sound23484, plays sound 8, shows message 0x130065, copies backups[3] over
 * backups[0], clears editPending and clears the selection. Then sets the
 * edited track's icon (panelWidgets[4]). */
void RevertPendingScoreEdit(NoteEditor *editor) {
    if (editor->editPending == 0) {
        ShowEditorPromptMessage(editor);
    } else {
        StopSoundHandle_02005be0(&editor->sound23484, 0);
        PlaySoundEffect(&editor->soundEffects, 8);
        SetPromptTextImmediate(editor, (s32)GetMessageString(&gMessageBank, 0x130065));
        MemCopyAsm(&editor->backups[3], (u32)&editor->backups[0], sizeof(MusicPattern));
        editor->editPending = 0;
        PlaySoundEditorOpenCloseSound(editor);
        ClearScoreSelection(editor);
    }
    SetSpriteAnimationIndex(editor->panelWidgets[4].image, (s16)((gMusicEditTrack * 3) + 0x114));
}
