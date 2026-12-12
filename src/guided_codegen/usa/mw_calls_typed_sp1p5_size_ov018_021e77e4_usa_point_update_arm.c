/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSoundEditorControl_021e77e4 ov018_021e77e4_usa_point_update
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define ShowControlWithParams target_02012198
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern MusicCallback target_02207820[]; /* the note editor's callback table */
extern s32 ShowControlWithParams();
extern s32 NNS_SndPlayerStopSeqByPlayerNo();

#define FIRST_TRACK_PLAYER 11  /* sequence players 11-15: probably the five tracks */
#define LIST_CONTROL(editor) ((MusicListControl *)(editor)->listControl22B34)

/* Shows the list control at 0x22B34 with table callback 65 and stops the
 * sequences on players 11-15. StopPlaybackAndShowControl does the same with
 * callback 135 after a sound effect. */
void ShowSoundEditorControl_021e77e4(NoteEditor *editor) {
    s32 player;

    ShowControlWithParams(LIST_CONTROL(editor), 2, 0x10, 1, 1);
    {
        MusicCallback callback = target_02207820[65];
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
