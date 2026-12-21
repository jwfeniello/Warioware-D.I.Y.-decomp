typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"

extern s32 gMusicEditPatternIndex;
extern MusicSong *gMusicEditSong;
void SetControlVisibility(void *, s32);
void InitBlankMusicPattern(void *);
void InitTempoTiming(void *, s32);
void ReturnMessageBar(void *);
void MI_CpuCopy8(void *, u32, u32);
void CopySoundTrackIcon(void *, void *);
void UploadDrumPreviewTiles(void *);
void SetSoundEditorPanelFlags_021e6f48(void *, s32);
void ConfigureScoreWindow(void *);
void RefreshScoreNoteSprites(void *);
void RefreshPatternOverview(void *);
void UpdateTrackSelectorSprite(void *);
void SetMusicSettingSpriteFrame107(void *, s32);
void SetMusicSettingSpriteFrame10C(void *, s32);
void UpdateTrackIndicatorSprite(void *);
void ComposeSongWithCurrentSettings(void *, s32, s32);

#define EDIT_PATTERN (&gMusicEditSong->patterns[gMusicEditPatternIndex])

/* NoteEditor.backups: [0] and [1] are saved and restored by the copy
 * functions below, [2] by OpenSongGenerator, [3] is saved here and
 * restored by RestoreSongNoteBackup. */

/* Resets the edited pattern (InitBlankMusicPattern), passes it to
 * ComposeSongWithCurrentSettings, sets playState to 1 and
 * redraws the score, track icon and setting sprites. */
void ComposeAndRefreshMusicTrack_021e794c(NoteEditor *editor) {
    UpdateTrackIndicatorSprite(editor);
    InitTempoTiming(&editor->timing, 0);
    editor->playState = 1;
    InitBlankMusicPattern(EDIT_PATTERN);
    ComposeSongWithCurrentSettings(&editor->generator, (s32)EDIT_PATTERN, 1);
    ConfigureScoreWindow(editor);
    CopySoundTrackIcon(&editor->picker, &editor->widgets314C[3]);
    UploadDrumPreviewTiles(&editor->picker);
    RefreshScoreNoteSprites(editor);
    RefreshPatternOverview(editor);
    SetMusicSettingSpriteFrame107(editor, 0);
    SetMusicSettingSpriteFrame10C(editor, 0);
}

/* Probably cancels the track settings prompt: copies the pattern saved by
 * OpenSongGenerator back into the edited pattern and redraws the
 * score, track icon and setting sprites. */
void RestoreTrackSettingsFromBackup(NoteEditor *editor) {
    editor->settingsOpen = 0;
    SetSoundEditorPanelFlags_021e6f48(editor, 0);
    SetControlVisibility(&editor->widgets44D4[3], 1);
    MI_CpuCopy8(&editor->backups[2], (u32)EDIT_PATTERN, sizeof(MusicPattern));
    ConfigureScoreWindow(editor);
    CopySoundTrackIcon(&editor->picker, &editor->widgets314C[3]);
    UploadDrumPreviewTiles(&editor->picker);
    RefreshScoreNoteSprites(editor);
    RefreshPatternOverview(editor);
    UpdateTrackSelectorSprite(editor);
    SetMusicSettingSpriteFrame107(editor, 0);
    SetMusicSettingSpriteFrame10C(editor, 0);
    UpdateTrackIndicatorSprite(editor);
    ReturnMessageBar(editor);
}

/* Copies the edited pattern to backups[0]. */
void SaveUndoPattern(NoteEditor *editor) {
    MI_CpuCopy8(EDIT_PATTERN, (u32)&editor->backups[0], sizeof(MusicPattern));
}

/* Copies backups[0] back into the edited pattern. */
void RestoreUndoPattern(NoteEditor *editor) {
    MI_CpuCopy8(&editor->backups[0], (u32)EDIT_PATTERN, sizeof(MusicPattern));
}

/* Copies the edited pattern to backups[1]. */
void SaveRedoPattern(NoteEditor *editor) {
    MI_CpuCopy8(EDIT_PATTERN, (u32)&editor->backups[1], sizeof(MusicPattern));
}

/* Copies backups[1] back into the edited pattern. */
void RestoreRedoPattern(NoteEditor *editor) {
    MI_CpuCopy8(&editor->backups[1], (u32)EDIT_PATTERN, sizeof(MusicPattern));
}

/* Copies the edited pattern to backups[3]. */
void CopySceneTrackRowToSave(NoteEditor *editor) {
    MI_CpuCopy8(EDIT_PATTERN, (u32)&editor->backups[3], sizeof(MusicPattern));
}
