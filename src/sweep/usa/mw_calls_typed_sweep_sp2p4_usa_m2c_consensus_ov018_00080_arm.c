/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComposeAndRefreshMusicTrack_021e794c ov018_021e794c_usa_m2c_consensus_sweep_sp2p4_natural
#define RestoreTrackSettingsFromBackup ov018_021e7a84_usa_m2c_consensus_sweep_sp2p4_natural
#define CopyTrackSettingsFromEditor ov018_021e973c_usa_m2c_consensus_sweep_sp2p4_byte
#define CopyTrackRowToScene2B9A9 ov018_021e977c_usa_m2c_consensus_sweep_sp2p4_byte
#define CopyTrackSettingsFromEditorAlt ov018_021e97b8_usa_m2c_consensus_sweep_sp2p4_byte
#define CopyTrackRowToScene2BABD ov018_021e97f8_usa_m2c_consensus_sweep_sp2p4_byte
#define CopySceneTrackRowToSave ov018_021e98dc_usa_m2c_consensus_sweep_sp2p4_byte
#define MemCopyAsm target_020956d8
#define InitTrackEntries target_0202e688
#define CopySoundTrackIcon target_021dee6c
#define UploadDrumPreviewTiles target_021def24
#define ConfigureScoreTouchRegion target_021ea214
#define RefreshScoreNoteSprites target_021ea7ec
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define UpdateTrackIndicatorSprite target_021eb0cc
#define ComposeSongWithCurrentSettings target_021f865c
#define gMusicEditPatternIndex target_021a2bac
#define gMusicEditSong target_021a2c50
#define SetControlVisibility target_0200ea20
#define InitTempoTiming target_020346e8
#define HideEditorPanelWithMotion target_02039864
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define UpdateTrackSelectorSprite target_021eadfc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"

extern s32 gMusicEditPatternIndex;
extern MusicSong *gMusicEditSong;
void SetControlVisibility(void *, s32);
void InitTrackEntries(void *);
void InitTempoTiming(void *, s32);
void HideEditorPanelWithMotion(void *);
void MemCopyAsm(void *, u32, u32);
void CopySoundTrackIcon(void *, void *);
void UploadDrumPreviewTiles(void *);
void SetSoundEditorPanelFlags_021e6f48(void *, s32);
void ConfigureScoreTouchRegion(void *);
void RefreshScoreNoteSprites(void *);
void target_021eac94(void *);
void UpdateTrackSelectorSprite(void *);
void SetMusicSettingSpriteFrame107(void *, s32);
void SetMusicSettingSpriteFrame10C(void *, s32);
void UpdateTrackIndicatorSprite(void *);
void ComposeSongWithCurrentSettings(void *, s32, s32);

#define EDIT_PATTERN (&gMusicEditSong->patterns[gMusicEditPatternIndex])

/* NoteEditor.backups: [0] and [1] are saved and restored by the copy
 * functions below, [2] by OpenTrackSettingsPrompt, [3] is saved here and
 * restored by RestoreSongNoteBackup. */

/* Resets the edited pattern (InitTrackEntries), passes it to
 * ComposeSongWithCurrentSettings, sets playState to 1 and
 * redraws the score, track icon and setting sprites. */
void ComposeAndRefreshMusicTrack_021e794c(NoteEditor *editor) {
    UpdateTrackIndicatorSprite(editor);
    InitTempoTiming(&editor->timing, 0);
    editor->playState = 1;
    InitTrackEntries(EDIT_PATTERN);
    ComposeSongWithCurrentSettings(&editor->generator, (s32)EDIT_PATTERN, 1);
    ConfigureScoreTouchRegion(editor);
    CopySoundTrackIcon(&editor->picker, &editor->widgets314C[3]);
    UploadDrumPreviewTiles(&editor->picker);
    RefreshScoreNoteSprites(editor);
    target_021eac94(editor);
    SetMusicSettingSpriteFrame107(editor, 0);
    SetMusicSettingSpriteFrame10C(editor, 0);
}

/* Probably cancels the track settings prompt: copies the pattern saved by
 * OpenTrackSettingsPrompt back into the edited pattern and redraws the
 * score, track icon and setting sprites. */
void RestoreTrackSettingsFromBackup(NoteEditor *editor) {
    editor->settingsOpen = 0;
    SetSoundEditorPanelFlags_021e6f48(editor, 0);
    SetControlVisibility(&editor->widgets44D4[3], 1);
    MemCopyAsm(&editor->backups[2], (u32)EDIT_PATTERN, sizeof(MusicPattern));
    ConfigureScoreTouchRegion(editor);
    CopySoundTrackIcon(&editor->picker, &editor->widgets314C[3]);
    UploadDrumPreviewTiles(&editor->picker);
    RefreshScoreNoteSprites(editor);
    target_021eac94(editor);
    UpdateTrackSelectorSprite(editor);
    SetMusicSettingSpriteFrame107(editor, 0);
    SetMusicSettingSpriteFrame10C(editor, 0);
    UpdateTrackIndicatorSprite(editor);
    HideEditorPanelWithMotion(editor);
}

/* Copies the edited pattern to backups[0]. */
void CopyTrackSettingsFromEditor(NoteEditor *editor) {
    MemCopyAsm(EDIT_PATTERN, (u32)&editor->backups[0], sizeof(MusicPattern));
}

/* Copies backups[0] back into the edited pattern. */
void CopyTrackRowToScene2B9A9(NoteEditor *editor) {
    MemCopyAsm(&editor->backups[0], (u32)EDIT_PATTERN, sizeof(MusicPattern));
}

/* Copies the edited pattern to backups[1]. */
void CopyTrackSettingsFromEditorAlt(NoteEditor *editor) {
    MemCopyAsm(EDIT_PATTERN, (u32)&editor->backups[1], sizeof(MusicPattern));
}

/* Copies backups[1] back into the edited pattern. */
void CopyTrackRowToScene2BABD(NoteEditor *editor) {
    MemCopyAsm(&editor->backups[1], (u32)EDIT_PATTERN, sizeof(MusicPattern));
}

/* Copies the edited pattern to backups[3]. */
void CopySceneTrackRowToSave(NoteEditor *editor) {
    MemCopyAsm(EDIT_PATTERN, (u32)&editor->backups[3], sizeof(MusicPattern));
}
