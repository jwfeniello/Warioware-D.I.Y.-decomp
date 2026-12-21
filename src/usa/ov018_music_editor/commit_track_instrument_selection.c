typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"

extern s32 gMessageBank;
extern s32 gMusicEditPatternIndex;
extern s32 gMusicEditTrack;
extern MusicSong *gMusicEditSong;
s8 *GetMessageString(s32 *, s32);
void ShowBarTextThenDefault(void *, s32);
void CopySoundTrackIcon(MusicInstrumentPicker *, MusicWidget *);
void UploadDrumPreviewTiles(MusicInstrumentPicker *);
void SetSoundEditorPanelFlags_021e6f48(void *, s32);
void ConfigureScoreWindow(void *);

/* Stores the instrument chosen in the editor (pickerValue) as the edited
 * track's instrument in the edited pattern (for the rhythm track this is the
 * drum kit), updates the track icon (and the drum preview tiles), and shows
 * message 0x130040 (0x130041 for the rhythm track). */
void CommitTrackInstrumentSelection(NoteEditor *editor) {
    s32 isRhythm;

    gMusicEditSong->patterns[gMusicEditPatternIndex].instrument[gMusicEditTrack] = (s8)editor->pickerValue;
    ConfigureScoreWindow(editor);
    CopySoundTrackIcon(&editor->picker, &editor->widgets314C[3]);
    if (gMusicEditTrack == MUSIC_RHYTHM_TRACK) {
        UploadDrumPreviewTiles(&editor->picker);
    }
    if (gMusicEditTrack == MUSIC_RHYTHM_TRACK) {
        isRhythm = 1;
    } else {
        isRhythm = 0;
    }
    ShowBarTextThenDefault(editor, (s32)GetMessageString(&gMessageBank, isRhythm + 0x130040));
    SetSoundEditorPanelFlags_021e6f48(editor, 0);
}
