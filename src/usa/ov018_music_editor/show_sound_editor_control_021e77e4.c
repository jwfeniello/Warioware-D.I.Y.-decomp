typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_lib_nitro.h"

extern MusicCallback gNoteEditorCallbacks[]; /* the note editor's callback table */

#define FIRST_TRACK_PLAYER 11  /* sequence players 11-15: probably the five tracks */
#define LIST_CONTROL(editor) ((MusicListControl *)(editor)->listControl22B34)

/* Shows the list control at 0x22B34 with table callback 65 and stops the
 * sequences on players 11-15. StopPlaybackAndShowControl does the same with
 * callback 135 after a sound effect. */
void ShowSoundEditorControl_021e77e4(NoteEditor *editor) {
    s32 player;

    StartDisplayFade(LIST_CONTROL(editor), 2, 0x10, 1, 1);
    {
        MusicCallback callback = gNoteEditorCallbacks[65];
        callback.word[1] -= 0x70;
        LIST_CONTROL(editor)->callback = callback;
    }
    player = 0;
    do {
        NNS_SndPlayerStopSeqByPlayerNo(player + FIRST_TRACK_PLAYER, 0x10);
        player += 1;
    } while (player < 4);
    NNS_SndPlayerStopSeqByPlayerNo(FIRST_TRACK_PLAYER + 4, 0x10);
}
