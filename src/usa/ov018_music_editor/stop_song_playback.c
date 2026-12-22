typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"

void UpdatePlayheadSprites(void *);
void StopNoteEditorVoices(void *);

/* Stops playback: clears playState, resets the timing to step 0, resets
 * overview[2] (sets bit 2 of its motionFlags and its imageFC to 1.0),
 * hides widgets5E5C[0], overview[49] and [44]-[48], updates the playhead
 * sprites and mutes the sound channels. */
void StopSongPlayback(NoteEditor *editor) {
    s32 i;

    editor->playState = 0;
    InitTempoTiming(&editor->timing, 0);
    SetEntryAnimation(&editor->overview[2], 0, 0);
    editor->overview[2].motionFlags = (u8) (editor->overview[2].motionFlags | 4);
    SetControlVisibility(&editor->widgets5E5C[0], 0);
    SetControlVisibility(&editor->overview[49], 0);
    UpdatePlayheadSprites(editor);
    i = 0;
    editor->overview[2].imageFC = 0x1000;
    do {
        SetControlVisibility(&editor->overview[i + 44], 0);
        i += 1;
    } while (i < 5);
    StopNoteEditorVoices(editor);
}
