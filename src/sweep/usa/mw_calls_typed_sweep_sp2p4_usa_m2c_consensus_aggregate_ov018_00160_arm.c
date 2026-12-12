/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreScoreScreenGraphics ov018_021ec314_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ApplySoundControlAndRefresh ov018_021ef1c8_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define gBgLayers target_021a0ad0
#define GetShownSongTempo target_021f78a0
#define PlaySoundEffect target_02005ba4
#define CopyGraphicsDataToVram target_02008f1c
#define SetEntryAnimation target_02011960
#define HideEditorPanelWithMotion target_02039864
#define SaveSongUndoSnapshotFromSource target_021f46b4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/music_editor.h"

extern MusicCallback gNoCallback; /* empty callback */
extern M2C_UNK gBgLayers;
u8 GetShownSongTempo(void *);
void PlaySoundEffect(void *, s32);
void CopyGraphicsDataToVram(void *, s32, void *, s32, u32);
void SetControlVisibility(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void HideEditorPanelWithMotion(void *);
void SaveSongUndoSnapshotFromSource(void *);

/* Note editor callback: copies the melodic score background (images[3])
 * back into VRAM, clears bit 7 of flags58 and the callbacks at 0x94 and
 * 0xEC, shows the keyboard list and hides the list at 0x1F424. */
void RestoreScoreScreenGraphics(NoteEditor *editor) {
    CopyGraphicsDataToVram(&gBgLayers, 0, editor->images[3].data, 0, (u32) editor->images[3].size);
    editor->flags58 = (u8) (editor->flags58 & ~0x80);
    editor->callback94 = gNoCallback;
    editor->callbackEC = gNoCallback;
    SetControlVisibility(&editor->keyList, 1);
    SetControlVisibility(&editor->flyingNotesList, 0);
}

/* Ends a tempo edit: hides the panel, clears the callbacks of `widget`,
 * resets songSettings[5], saves an undo snapshot if the tempo differs from
 * the one saved when the drag started, and plays sound effect 0x39. */
void ApplySoundControlAndRefresh(ArrangementScene *scene, MusicWidget *widget) {
    HideEditorPanelWithMotion(scene);
    widget->callback74 = gNoCallback;
    widget->callback5C = gNoCallback;
    SetEntryAnimation(&scene->songSettings[5], 0, 0);
    if (scene->dragStartTempo != GetShownSongTempo(scene)) {
        SaveSongUndoSnapshotFromSource(scene);
    }
    PlaySoundEffect(&scene->soundEffects, 0x39);
}
